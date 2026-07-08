#version 330 core
out vec4 FragColor;

in vec3 crntPos;
in vec3 Normal;

uniform samplerCube skybox;
uniform vec3 camPos;
uniform int renderMode;

// Mode-specific parameters
uniform float refractiveIndex;  // Mode 1: Refraction
uniform float fresnelEta;       // Mode 2: Fresnel refraction
uniform float fresnelF0;        // Mode 2: Fresnel base reflectivity
uniform float etaR;             // Mode 3: Red channel IOR
uniform float etaG;             // Mode 3: Green channel IOR
uniform float etaB;             // Mode 3: Blue channel IOR
uniform float chromaticF0;      // Mode 3: Chromatic Fresnel base

// Schlick Fresnel
float fresnelSchlick(vec3 I, vec3 N, float F0)
{
    return F0 + (1.0 - F0) * pow(1.0 - max(dot(-I, N), 0.0), 5.0);
}

void main()
{
    vec3 N = normalize(Normal);
    vec3 I = normalize(crntPos - camPos);

    vec3 reflected = texture(skybox, reflect(I, N)).rgb;

    if (renderMode == 0)
    {
        FragColor = vec4(reflected, 1.0);
        return;
    }

    if (renderMode == 1)
    {
        vec3 refracted = texture(skybox, refract(I, N, refractiveIndex)).rgb;
        FragColor = vec4(refracted, 1.0);
        return;
    }

    if (renderMode == 2)
    {
        vec3 refracted = texture(skybox, refract(I, N, fresnelEta)).rgb;

        float F = fresnelSchlick(I, N, fresnelF0);
        vec3 color = mix(refracted, reflected, F);

        FragColor = vec4(color, 1.0);
        return;
    }

    if (renderMode == 3)
    {
        vec3 refractedColor;
        refractedColor.r = texture(skybox, refract(I, N, etaR)).r;
        refractedColor.g = texture(skybox, refract(I, N, etaG)).g;
        refractedColor.b = texture(skybox, refract(I, N, etaB)).b;

        float F = fresnelSchlick(I, N, chromaticF0);
        vec3 color = mix(refractedColor, reflected, F);

        FragColor = vec4(color, 1.0);
        return;
    }

    FragColor = vec4(1.0, 0.0, 1.0, 1.0);
}
