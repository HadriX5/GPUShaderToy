#version 330 core
layout (location = 0) in vec4 vPosition;
layout (location = 1) in vec4 vColor;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

uniform vec3 ambientLight;

const int MAX_LIGHTS = 8;

struct PointLight {
    vec3  Ia;
    vec3  Id;
    vec3  Is;

    vec3  pos;

    float a;
    float b;
    float c;
    
    bool  enabled;
};

uniform PointLight pointLights[MAX_LIGHTS];
uniform int numLights;

out vec4 color;

void main() {
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vPosition;
    color = vColor;  // simplement passa el color del vèrtex
}