#version 330 core

// Outputs colors in RGBA
out vec4 FragColor;
uniform vec4 lightColor;
uniform vec3 lightPos;
//uniform float shininess;
//uniform float specStrength;

in vec3 FragPos;
in vec3 Normal;
uniform vec3 camPos;


void main()
{    
	vec3 albedo = vec3(0.8, 0.5, 0.3); 

	vec3 surfaceNormal = normalize(Normal);
	vec3 lightDir = normalize(lightPos - FragPos);
	vec3 viewDir = normalize(camPos - FragPos);
	vec3 reflectDir = reflect(-lightDir, surfaceNormal);
	float shininess=64.0;
    float specStrength=100.0;


    float ambient = 0.6f;

	float intensity = max(dot(surfaceNormal, lightDir), 0.0f);
	float specIntensity = specStrength * pow(max(dot(viewDir, reflectDir), 0.0f), shininess);

	FragColor = vec4(albedo * lightColor.rgb * (ambient + intensity + specIntensity), 1.0);
}