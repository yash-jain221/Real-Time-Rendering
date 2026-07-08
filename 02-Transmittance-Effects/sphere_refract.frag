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

    float eta = 1.0 / 1.52; // air ? glass
    vec3 refractedDir = refract(I, N, eta);

    vec3 color = texture(skybox, refractedDir).rgb;

    FragColor = vec4(color, 1.0);
}
