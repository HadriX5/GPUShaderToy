#version 330 core

in vec3 normalColor; // Rebut del vertex shader ja interpolat 
out vec4 fColor;

void main() {
    fColor = vec4(normalColor, 1.0); 
}