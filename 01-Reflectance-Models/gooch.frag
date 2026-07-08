#version 330 core

out vec4 FragColor;
uniform vec4 lightColor;
uniform vec3 lightPos;
uniform vec3 coolColor;
uniform vec3 warmColor;
uniform float kWarm;
uniform float kCool;

in vec3 crntPos;
in vec2 texCoord;
in vec3 Normal;
uniform vec3 camPos;

void main()
{   
	vec3 N = normalize(Normal);
	vec3 L = normalize(lightPos - crntPos);

	float NL = dot(N, L);
	float k = clamp((NL + 1.0) * 0.5, 0.0, 1.0);

	vec3 cool = coolColor;
	vec3 warm = warmColor;

	vec3 color = mix(cool, warm, k);

	FragColor = vec4(color * lightColor.rgb, 1.0);
}