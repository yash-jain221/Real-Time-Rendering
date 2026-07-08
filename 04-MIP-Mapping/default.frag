#version 330 core
out vec4 FragColor;

in vec2 texCoord;

uniform sampler2D diffuse0;
uniform float scaleNumTiles;

void main()
{    
    FragColor = texture(diffuse0, texCoord*scaleNumTiles);
}