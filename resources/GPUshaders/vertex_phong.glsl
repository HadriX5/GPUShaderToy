#version 330 core

layout (location = 0) in vec4 vPosition;
layout (location = 2) in vec4 vNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

// Variables que passarem al fragment shader per interpolar
out vec3 fPosition; // Fragment position
out vec3 fNormal; // Fragment normal

void main() {
    // Calculem la posició del vèrtex respecte a la càmera
    vec4 viewPos = modelMatrix * vPosition; // Posició en l'espai del món
    fPosition = viewPos.xyz;

    // Calculem la normal correctament escalada i rotada a l'espai de la càmera
    mat3 normalMatrix = mat3(transpose(inverse(modelMatrix)));
    fNormal = normalMatrix * vNormal.xyz;

    // Posició final a la pantalla
    gl_Position = projectionMatrix * viewMatrix * viewPos;
}