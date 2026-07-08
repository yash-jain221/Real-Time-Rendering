#version 330 core
out vec4 FragColor;

in vec3 crntPos;
in vec3 Normal;

uniform float sigma;
uniform float ambientStrength;
uniform vec3 lightPos;
uniform vec3 camPos;
uniform vec4 lightColor;

void main()
{
    vec3 N = normalize(Normal);
    vec3 L = normalize(lightPos - crntPos);
    vec3 V = normalize(camPos - crntPos);

    float NL = max(dot(N, L), 0.0);
    float NV = max(dot(N, V), 0.0);

    float sigma = sigma; // roughness strength
    float sigma2 = sigma * sigma; 

    float A = 1.0 - (sigma2 / (2.0 * (sigma2 + 0.33))); //brightness
    float B = 0.45 * sigma2 / (sigma2 + 0.09); //roughness

    float alpha = max(acos(NL), acos(NV)); //steeper angle
    float beta  = min(acos(NL), acos(NV)); //shallower angle

    vec3 Lproj = normalize(L - N * NL); //light projection on tangent plane
    vec3 Vproj = normalize(V - N * NV); //view projection on tangent plane
    float gamma = max(dot(Lproj, Vproj), 0.0); //angle between projections

    float orenNayar = NL * (A + B * gamma * sin(alpha) * tan(beta)); 

    vec3 albedo = vec3(0.8, 0.5, 0.3);
    vec3 color = albedo * orenNayar * lightColor.rgb + ambientStrength * albedo;

    FragColor = vec4(color, 1.0);
}
