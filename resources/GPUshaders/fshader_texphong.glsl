#version 330 core

in vec3 fPosition; // Fragment position
in vec3 fNormal; // Fragment normal
in vec2 fTexCoord; // Texture coordinates

out vec4 FragColor;

// Variables de textura i material
uniform sampler2D tex0;

struct Material {
    vec3 Ka; // Ambient
    vec3 Kd; // Difús (Base)
    vec3 Ks; // Especular
    float shininess;
    // Opacity eliminat per compatibilitat amb el C++
};
uniform Material mat;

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

uniform PointLight pointLights[MAX_LIGHTS];
uniform vec3 globalAmbientLight;
uniform vec3 viewPos;

void main() {
    vec3 texColor = texture(tex0, fTexCoord).rgb;
    
    vec3 mixed = 0.75 * texColor + 0.25 * mat.Kd; // Barreja segons enunciat

    // CORRECCIÓ: Noms de les variables lligats amb els in/uniform
    vec3 N = normalize(fNormal);
    vec3 V = normalize(viewPos - fPosition);

    vec3 ambient = mat.Ka * globalAmbientLight;
    vec3 finalColor = ambient;

    // CORRECCIÓ: Utilitzem MAX_LIGHTS directament per evitar problemes del mètode .length()
    for (int i = 0; i < MAX_LIGHTS; ++i) {
        if (!pointLights[i].enabled) continue;

        vec3 lightDir = pointLights[i].pos - fPosition;
        float distance = length(lightDir);

        vec3 L = normalize(lightDir);
        vec3 H = normalize(L + V);

        float attenuation = 1.0 / (pointLights[i].a + pointLights[i].b * distance + pointLights[i].c * distance * distance);

        float NdotL = max(dot(N, L), 0.0);
        vec3 diffuse = pointLights[i].Id * mixed * NdotL;

        float NdotH = max(dot(N, H), 0.0);
        vec3 specular = pointLights[i].Is * mat.Ks * pow(NdotH, mat.shininess);

        finalColor += attenuation * (diffuse + specular);
    }

    // Alpha fix a 1.0 (opac totalment)
    FragColor = vec4(finalColor, 1.0);
}