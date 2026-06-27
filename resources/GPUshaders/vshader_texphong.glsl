#version 330 core

// Rebem les dades des del C++ (els VBOs)
layout (location = 0) in vec4 vPosition;
layout (location = 2) in vec4 vNormal;
layout (location = 3) in vec2 vTexCoord; 

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

// Variables que enviem al Fragment Shader
out vec3 fPosition; 
out vec3 fNormal;
out vec2 fTexCoord;

void main() {
    // Passem la coordenada de textura directament sense tocar-la
    fTexCoord = vTexCoord;

    // CORRECCIÓ 1: worldPos és un vec4, no un mat4
    vec4 worldPos = modelMatrix * vPosition;
    fPosition = worldPos.xyz;

    // Calculem la normal correctament respecte a les transformacions
    mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
    fNormal = normalize(normalMatrix * vNormal.xyz);
    
    // CORRECCIÓ 2: Utilitzem les matrius correctes per a la posició a pantalla
    gl_Position = projectionMatrix * viewMatrix * worldPos;
}