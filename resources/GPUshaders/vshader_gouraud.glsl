#version 330 core

layout (location = 0) in vec4 vPosition;
layout (location = 2) in vec4 vNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

uniform vec3 ambientLight;
uniform vec3 viewPos;

const int MAX_LIGHTS = 8;

struct PointLight {
    vec3 Ia;
    vec3 Id;
    vec3 Is;

    vec3 pos;

    float a;
    float b;
    float c;

    bool enabled;
};

uniform PointLight pointLights[MAX_LIGHTS];
uniform int numLights;

struct Material {
    vec3 Ka;
    vec3 Kd;
    vec3 Ks;

    float shininess;
    float opacity;
};

uniform Material material;

out vec4 color;

void main() {
    // Calculate world space position
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vPosition;

    vec4 worldPos = modelMatrix * vPosition; // Posició en l'espai del món

    vec3 N = normalize(mat3(transpose(inverse(modelMatrix))) * vNormal.xyz); // Normal transformada al món

    vec3 V = normalize(viewPos - worldPos.xyz);

    vec3 ambient = material.Ka * ambientLight;
    vec3 result = ambient;

    for (int i = 0; i < numLights; ++i) {
        if (!pointLights[i].enabled) continue;
        
        vec3 L = normalize(pointLights[i].pos - worldPos.xyz);
        vec3 H = normalize(L + V);
        
        float NdotL = max(dot(N, L), 0.0);
        result += material.Kd * pointLights[i].Id * NdotL;

        float NdotH = pow(max(dot(N, H), 0.0), material.shininess);
        result += material.Ks * pointLights[i].Is * NdotH;
    }

    color = vec4(result, material.opacity);
}