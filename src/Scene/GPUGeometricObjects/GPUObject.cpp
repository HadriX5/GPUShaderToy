#include "GPUObject.hpp"

GPUObject::GPUObject()
{
    material = nullptr;
}

void GPUObject::setMaterial(shared_ptr<GPUMaterial> m) {
    material = m;
}


shared_ptr<GPUMaterial> GPUObject::getMaterial() {
    return material;
}


void GPUObject::toGPU(GLuint p)
{
    this->program = p;   

    glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &vertex_buffer);
    glGenBuffers(1, &normal_buffer);
    glGenBuffers(1, &color_buffer);
    glGenBuffers(1, &texture_buffer);

    glBindVertexArray(VAO);
	// Vertex positions
	glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vec4) * objectVertices.size(), &objectVertices[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(ATTRIB_POSITION);
	glVertexAttribPointer(ATTRIB_POSITION, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);

    if (!objectNormals.empty()) {
        glBindBuffer(GL_ARRAY_BUFFER, normal_buffer);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vec4) * objectNormals.size(), &objectNormals[0], GL_STATIC_DRAW);
        glEnableVertexAttribArray(ATTRIB_NORMAL); // Canal 2 
        glVertexAttribPointer(ATTRIB_NORMAL, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);
    }

	// Vertex colours
    if (!objectColors.empty()) {
        glBindBuffer(GL_ARRAY_BUFFER, color_buffer);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vec4) * objectColors.size(), &objectColors[0], GL_STATIC_DRAW);
        glEnableVertexAttribArray(ATTRIB_COLOR);
        glVertexAttribPointer(ATTRIB_COLOR, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), 0);
    }

    // TO DO: pasar les normals de cada vertexs a la GPU

    // Texture coordinates
    if (!objectTextures.empty()) {
        glBindBuffer(GL_ARRAY_BUFFER, texture_buffer);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vec2) * objectTextures.size(), &objectTextures[0], GL_STATIC_DRAW);
        glEnableVertexAttribArray(ATTRIB_TEXCOORD);
        glVertexAttribPointer(ATTRIB_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), 0);
    }

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

}

void GPUObject::draw()
{
    // TO DO: A modificar si es necessari
    GLuint loc = glGetUniformLocation(program, "modelMatrix");
    if (loc != -1) {
        glUniformMatrix4fv(loc, 1, GL_FALSE, &modelMatrix[0][0]);
    }
    
    // Passem el material a la GPU si existeix
    if (material) {
        material->toGPU(program);
    }
    rebindTexture();
    
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, objectVertices.size());
    glBindVertexArray(0);
}


// Mètodes per tractar les textures

// Metode per inicialitzar la textura un cop llegida de disc
void GPUObject::initTextureGL(const char *filename)
{
    if (material) {
        material->initTextureGL(filename);
    }
}
    

// Reactivar la textura en cas de canvi de shader al shader de textura
void GPUObject::rebindTexture() 
{
    if (material) {
        material->rebindTexture();
    }
}

/*
void GPUObject::aplicaTG(const glm::mat4 &m)
{
    for (auto &v : objectVertices) {
        v = m * v;
    }

    if (!objectNormals.empty()) {
        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(m)));
        for (auto &n4 : objectNormals) {
            glm::vec3 n = glm::normalize(normalMatrix * glm::vec3(n4));
            n4 = glm::vec4(n, 0.0f);
        }
    }
}
*/

void GPUObject::aplicaTG(const glm::mat4 &m)
{
    modelMatrix = m;
}