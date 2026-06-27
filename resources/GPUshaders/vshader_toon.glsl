#version 330 core

layout (location = 0) in vec4 vPosition;
layout (location = 2) in vec3 vNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 N;
out vec3 fragPos;

void main() {
    // Calculem la posició final del vèrtex
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vPosition;

    vec4 worldPos = modelMatrix * vPosition;
    fragPos = worldPos.xyz;
    N = mat3(transpose(inverse(modelMatrix))) * vNormal.xyz;
}