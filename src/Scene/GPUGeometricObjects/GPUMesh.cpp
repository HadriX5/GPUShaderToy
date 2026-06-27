#include "GPUMesh.hpp"

GPUMesh::GPUMesh(const string &fileName): GPUObject() {
    nom = fileName;
    load(fileName);
}

/**
 * @brief GPUMesh::~GPUMesh()
 */
GPUMesh::~GPUMesh() {
    if (cares.size() > 0) cares.clear();
    if (vertexs.size() > 0) vertexs.clear();
}





// Funcions per carrega de la mesh des d'un .obj

// Funció per eliminar espais al principi i final d'una cadena
void trim(std::string &str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    size_t end = str.find_last_not_of(" \t\r\n");
    str = (start == std::string::npos || end == std::string::npos) ? "" : str.substr(start, end - start + 1);
}

// Funció per dividir una cadena en parts utilitzant espais com a separador
std::vector<std::string> split(const std::string &str) {
    std::vector<std::string> tokens;
    std::istringstream stream(str);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

void GPUMesh::make() {
    objectVertices.clear();
    objectNormals.clear();
    objectTextures.clear();
    objectColors.clear();

    for (size_t i = 0; i < cares.size(); i++) {
        GPUFace f = cares[i];

        // Càlcul normal per defecte si no n'hi ha
        vec4 faceNormal(0.0f, 0.0f, 0.0f, 0.0f);
        if (f.idxNormals.empty() && f.idxVertices.size() >= 3) {
            vec3 v0 = vec3(vertexs[f.idxVertices[0]]);
            vec3 v1 = vec3(vertexs[f.idxVertices[1]]);
            vec3 v2 = vec3(vertexs[f.idxVertices[2]]);
            vec3 n  = normalize(cross(v1 - v0, v2 - v0));
            faceNormal = vec4(n, 0.0f);
        }
        
        for (size_t j = 0; j < f.idxVertices.size(); j++) {
            // Vèrtex
            int idx = f.idxVertices[j];
            objectVertices.push_back(vertexs[idx]);

            // Color
            vec4 color = vec4((rand() % 100) / 100.0, (rand() % 100) / 100.0, (rand() % 100) / 100.0, 1.0);
            objectColors.push_back(color);

            // Normal
            if (!f.idxNormals.empty() && j < f.idxNormals.size() && f.idxNormals[j] != -1) {
                objectNormals.push_back(normalsVertexs[f.idxNormals[j]]);
            } else {
                objectNormals.push_back(faceNormal);
            }

            // Textura
            if (!f.idxTextures.empty() && j < f.idxTextures.size() && f.idxTextures[j] != -1) {
                // MAPPING DIRECTE: L'objecte té coordenades UV al fitxer
                int ti = f.idxTextures[j];
                if (ti >= 0 && (size_t)ti < textVertexs.size()) {
                    objectTextures.push_back(textVertexs[ti]);
                } else {
                    objectTextures.push_back(vec2(0.5f, 0.5f)); 
                }
            } else {
                // Suposem l'objecte centrat a (0,0,0). El vector des del centre al vèrtex p és p.
                vec3 p = vec3(vertexs[idx]); 
                float len = length(p);
                
                if (len > 0.0001f) {
                    // Vector unitari (com demana l'enunciat)
                    vec3 p_norm = p / len; 
                    
                    // Apliquem la fórmula exacta de l'enunciat:
                    // u = 0.5 - arctan2(z, x) / 2π
                    // v = 0.5 - arcsin(y) / π
                    const float PI = glm::pi<float>(); 
                    
                    // En C++ utilitzem atan2 (tal com especifica la NOTA de l'enunciat)
                    float u = 0.5f - (atan2(p_norm.z, p_norm.x) / (2.0f * PI));
                    float v = 0.5f + (asin(p_norm.y) / PI);
                    
                    objectTextures.push_back(vec2(u, v));
                } else {
                    // Cas de seguretat si el vèrtex és exactament al centre
                    objectTextures.push_back(vec2(0.5f, 0.5f)); 
                }
            }
        }
    }
}

void GPUMesh::load(const std::string &fileName) {
    std::ifstream file(fileName);
    if (!file) {
        std::cerr << "Boundary object file not found.\n";
        return;
    }

    vertexs.clear();
    cares.clear();
    normalsVertexs.clear();
    textVertexs.clear();

    std::string line;
    while (std::getline(file, line)) {
        trim(line);
        if (line.empty() || line[0] == '#') continue;

        std::vector<std::string> lineParts = split(line);
        if (lineParts.empty()) continue;

        if (lineParts[0] == "v" && lineParts.size() >= 4) {
            vertexs.push_back(glm::vec4(std::stof(lineParts[1]), std::stof(lineParts[2]), std::stof(lineParts[3]), 1.0f));
        }
        else if (lineParts[0] == "vn" && lineParts.size() >= 4) {
            normalsVertexs.push_back(glm::vec4(std::stof(lineParts[1]), std::stof(lineParts[2]), std::stof(lineParts[3]), 0.0f));
        }
        else if (lineParts[0] == "vt" && lineParts.size() >= 3) {
            textVertexs.push_back(glm::vec2(std::stof(lineParts[1]), std::stof(lineParts[2])));
        }
        else if (lineParts[0] == "f" && lineParts.size() >= 4) {
            std::vector<int> tempV, tempT, tempN;
            
            for (size_t i = 1; i < lineParts.size(); ++i) {  
                std::string token = lineParts[i];
                int idxVertex = -1, idxTexture = -1, idxNormal = -1;
                
                size_t pos1 = token.find('/');
                if (pos1 != std::string::npos) {
                    idxVertex = std::stoi(token.substr(0, pos1)) - 1;
                    size_t pos2 = token.find('/', pos1 + 1);
                    if (pos2 != std::string::npos) {
                        if (pos2 > pos1 + 1) idxTexture = std::stoi(token.substr(pos1 + 1, pos2 - pos1 - 1)) - 1;
                        if (token.length() > pos2 + 1) idxNormal = std::stoi(token.substr(pos2 + 1)) - 1;
                    } else {
                        idxTexture = std::stoi(token.substr(pos1 + 1)) - 1;
                    }
                } else {
                    idxVertex = std::stoi(token) - 1;
                }
                
                tempV.push_back(idxVertex);
                tempT.push_back(idxTexture);
                tempN.push_back(idxNormal);
            }
            
            // Triangulació
            for (size_t i = 1; i < tempV.size() - 1; ++i) {
                GPUFace face;
                face.idxVertices.push_back(tempV[0]);
                face.idxVertices.push_back(tempV[i]);
                face.idxVertices.push_back(tempV[i+1]);
                
                face.idxTextures.push_back(tempT[0]);
                face.idxTextures.push_back(tempT[i]);
                face.idxTextures.push_back(tempT[i+1]);
                
                if (tempN[0] != -1) {
                    face.idxNormals.push_back(tempN[0]);
                    face.idxNormals.push_back(tempN[i]);
                    face.idxNormals.push_back(tempN[i+1]);
                }
                cares.push_back(face); 
            }
        }
    }
    file.close();
}




