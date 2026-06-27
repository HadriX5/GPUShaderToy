#version 330 core

layout (location = 0) in vec4 vPosition;
layout (location = 2) in vec4 vNormal; // Rebi la normal pel canal 

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 normalColor; // Color que passarem al fragment shader

void main() {
    // Calculem la posició final del vèrtex
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vPosition;

    vec3 normal = normalize(vNormal.xyz);
    normalColor = 0.5 * (normal + vec3(1.0)); // Convertim la normal a un color RGB
}