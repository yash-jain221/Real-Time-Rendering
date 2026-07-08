#version 330 core
out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;
in mat3 TBN;

uniform sampler2D diffuse0;
uniform sampler2D normal0;
uniform vec3 lightPos;
uniform vec3 camPos;
uniform bool enableNormalMapping;
uniform float bumpScale;
uniform float lightIntensity;
uniform vec3 lightColor;

void main()
{


    vec3 albedo = vec3(1.0, 1.0, 1.0);
   
     vec3 normal;
    if (enableNormalMapping) {
     
        float height = texture(normal0, TexCoords).r;
        
        vec2 texelSize = 1.0 / textureSize(normal0, 0);
        float heightRight = texture(normal0, TexCoords + vec2(texelSize.x, 0.0)).r;
        float heightUp = texture(normal0, TexCoords + vec2(0.0, texelSize.y)).r;
       
        vec3 tangentNormal;
        tangentNormal.x = (height - heightRight) * bumpScale;
        tangentNormal.y = (height - heightUp) * bumpScale;
        tangentNormal.z = 1.0;
        tangentNormal = normalize(tangentNormal);
        
        normal = normalize(TBN * tangentNormal);
    } else {
        normal = normalize(TBN[2]);
    }
    
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(camPos - FragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);

    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = diff * albedo * lightColor * lightIntensity;

    float spec = pow(max(dot(normal, halfwayDir), 0.0), 32.0);
    vec3 specular = spec * lightColor * lightIntensity;

    vec3 ambient = 0.3 * albedo;
    
    FragColor = vec4(ambient + diffuse + specular, 1.0);
}
