#version 330 core

in vec3 N;
in vec3 fragPos;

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
    vec3 normal = normalize(N);
    vec3 V = normalize(viewPos - fragPos);

	vec3 ambient = material.Ka * ambientLight;
    vec3 finalColor = ambient;

	for (int i = 0; i < numLights; i++) {
		if (!pointLights[i].enabled) continue;

		vec3 L = normalize(pointLights[i].pos - fragPos);
		float NdotL = max(dot(normal, L), 0.0);
		float toon = 0.0;

		if (NdotL < 0.25) toon = 0.15;
    	else if (NdotL < 0.50) toon = 0.45;
    	else if (NdotL < 0.75) toon = 0.75;
		else toon = 1.0;

		float NdotV = max(dot(normal, V), 0.0);
		float silhouette = clamp(1.0 - NdotV, 0.0, 1.0);

		float toonFact = toon * silhouette;

		finalColor += material.Kd * pointLights[i].Id * toonFact;		

	}

	color = vec4(finalColor, material.opacity);
}
