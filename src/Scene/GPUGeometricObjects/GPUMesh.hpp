#pragma once

#include <vector>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <glm/glm.hpp>

#include "GPUObject.hpp"
#include "GPUFace.hpp"

using namespace std;

class GPUMesh : public GPUObject
{
public:
    GPUMesh() {};
    GPUMesh(const string &fileName);

    virtual ~GPUMesh();
    void make();

protected:
    string nom; // nom del fitxer
    vector<GPUFace> cares;       // faces o cares de l'objecte
    vector<vec4> vertexs;        // vertexs de l'objecte sense repetits
    vector<vec4> normalsVertexs; // normals de l'objecte sense repetits
    vector<vec2> textVertexs;    // coordenades de textures sense repetits
   
private:
    void load(const std::string &fileName);

};

