#version 330 core

layout (location = 0) in vec4 vPosition;
layout (location = 2) in vec4 vNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

// Material properties
struct Material {
    vec3 Ka;        // Ambient coefficient
    vec3 Kd;        // Diffuse coefficient
    vec3 Ks;        // Specular coefficient
    float shininess;
};

uniform Material material;

out vec4 color;

void main() {
    // Calculate world space position
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vPosition;
    
    // Para ara, mostrem només el Kd (component difusa del material)
    color = vec4(material.Kd, 1.0);
}
