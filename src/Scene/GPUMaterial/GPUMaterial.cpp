#include "GPUMaterial.hpp"


GPUMaterial::GPUMaterial(): Ka(0.2f), Kd(1.0f), Ks(0.8f), shader(nullptr) {
    shininess = 100.0f;
    opacity = 1;
};
GPUMaterial::GPUMaterial(vec3 d):  Ka(0.2f), Kd(d), Ks(0.8f), shader(nullptr) {
    shininess = 100.0f;
    opacity = 1;
};

GPUMaterial::GPUMaterial(vec3 a, vec3 d, vec3 s, float shininess):  Ka(a), Kd(d), Ks(s), shininess(shininess), shader(nullptr) {
    opacity = 1;
};

void GPUMaterial::toGPU(GLuint program) {
    // Hem d'enviar les propietats del material a la GPU com a struct uniform
    
    // Obtenim les ubicacions del struct Material
    GLint kaLoc = glGetUniformLocation(program, "material.Ka");
    GLint kdLoc = glGetUniformLocation(program, "material.Kd");
    GLint ksLoc = glGetUniformLocation(program, "material.Ks");
    GLint shininessLoc = glGetUniformLocation(program, "material.shininess");
    
    // Passem els valors al shader
    if (kaLoc != -1) {
        glUniform3fv(kaLoc, 1, glm::value_ptr(Ka));
    }
    if (kdLoc != -1) {
        glUniform3fv(kdLoc, 1, glm::value_ptr(Kd));
    }
    if (ksLoc != -1) {
        glUniform3fv(ksLoc, 1, glm::value_ptr(Ks));
    }
    if (shininessLoc != -1) {
        glUniform1f(shininessLoc, shininess);
    }
}

// Mètodes per tractar les textures

// Metode per inicialitzar la textura un cop llegida de disc
void GPUMaterial::initTextureGL(const char *filename)
{
    if (textureID != 0) {
        glDeleteTextures(1, &textureID);
    }

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    // Load image, create texture and generate mipmaps
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true); // flip y-axis during image loading
    unsigned char *data = stbi_load(filename, &width, &height, &nrChannels, 0);
    
    if (data) {
        if (nrChannels == 3) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        } else if (nrChannels == 4) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        }
        glGenerateMipmap(GL_TEXTURE_2D);
        std::cout << "Texture loaded successfully: " << filename << ", channels: " << nrChannels << std::endl;
    } else {
        std::cerr << "Failed to load texture: " << filename << std::endl;
    }
    
    stbi_image_free(data);
    
}

// Reactivar la textura en cas de canvi de shader al shader de textura
void GPUMaterial::rebindTexture() 
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    // Set texture sampler uniform
    GLint textureLoc = glGetUniformLocation(program, "textureMap");
    if (textureLoc != -1) {
        glUniform1i(textureLoc, 0);
    }
}
