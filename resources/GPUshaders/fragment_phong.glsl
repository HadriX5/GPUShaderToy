#version 330 core

in vec3 fPosition; // Fragment position
in vec3 fNormal; // Fragment normal

out vec4 FragColor; // Fragment output color

struct Material {
    vec3 Ka;
    vec3 Kd;
    vec3 Ks;

    float shininess;
    float opacity;
};
uniform Material material;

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
const int MAX_LIGHTS = 8;
uniform PointLight pointLights[MAX_LIGHTS]; // El codi suporta múltiples llums
uniform int numLights;

uniform vec3 viewPos;
uniform vec3 ambientLight;

void main() {
    // Vectors base normalitzats
    vec3 N = normalize(fNormal);
    vec3 V = normalize(viewPos - fPosition);
    
    // Component Ambient global de l'escena
    vec3 ambient = ambientLight * material.Ka;
    vec3 finalColor = ambient;
    
    for (int i = 0; i < numLights; ++i) {
        if (!pointLights[i].enabled) continue;

        vec3 lightDir = pointLights[i].pos - fPosition;

        // Attenuation
        float dist = length(lightDir);
        float attenuation = 1.0 / (pointLights[i].a + pointLights[i].b * dist + pointLights[i].c * dist * dist);

        // Diffuse i Specular
        vec3 L = normalize(lightDir);
        vec3 H = normalize(L + V);

        float NdotL = max(dot(N, L), 0.0);
        float NdotH = max(dot(N, H), 0.0);

        vec3 diffuse = pointLights[i].Id * material.Kd * NdotL;
        vec3 specular = pointLights[i].Is * material.Ks * pow(NdotH, material.shininess);

        finalColor += material.Ka * pointLights[i].Ia;
        finalColor += attenuation * (diffuse + specular);
    }
    
    
    FragColor = vec4(finalColor, material.opacity);
}