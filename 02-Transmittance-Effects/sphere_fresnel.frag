#version 330 core
out vec4 FragColor;

in vec3 crntPos;
in vec3 Normal;

uniform samplerCube skybox;
uniform vec3 camPos;

void main()
{
    vec3 I = normalize(crntPos - camPos);
    vec3 N = normalize(Normal);

    float eta = 1.0 / 1.52;

    vec3 reflected = texture(skybox, reflect(I, N)).rgb;
    vec3 refracted = texture(skybox, refract(I, N, eta)).rgb;

    // Schlick approximation
    float fresnel = pow(1.0 - max(dot(-I, N), 0.0), 5.0);

    vec3 color = mix(refracted, reflected, fresnel);
    FragColor = vec4(color, 1.0);
}
