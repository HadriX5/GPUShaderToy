#pragma once

#include "external/ImGuiFileDialog/stb/stb_image.h"
#include "external/ImGuiFileDialog/stb/stb_image_write.h"
#include <iostream>
#include <stdlib.h>

#include <glm/glm.hpp>

using namespace std;
using namespace glm;

class Image {
public:

    Image() : data(nullptr), width(0), height(0), channels(0), stbAllocated(false) {};
    Image(int w, int h, int c) : data(new unsigned char[w * h * c]), width(w), height(h), channels(c), stbAllocated(false) {};
    // Funció per carregar la imatge
    Image(const char* filename); 

    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;
    Image(Image&& other) noexcept;
    Image& operator=(Image&& other) noexcept;

    unsigned char * getData() {
        return data;
    };

    const unsigned char* getData() const {
        return data;
    };

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getChannels() const { return channels; }
    bool isValid() const { return data != nullptr && width > 0 && height > 0 && channels > 0; }

    // Funció per obtenir el color d'un píxel (x, y)
    glm::vec3 getPixelColor(int x, int y) const;

    // Funció per obtenir el color d'un píxel amb coordenades de textura (u, v)
    glm::vec3 getPixelColor(vec2 uv) const;

    // Funció per posar el color d'un píxel (x, y)    
    void setPixelColor(int x, int y, glm::vec3 color);

    void saveImage(const char* filename) const;

    void resize(int w, int h);

    void freeImage();

    ~Image();

    private:
        void release();
        unsigned char* data;  // Punter als píxels de la imatge
        int width, height, channels;
        bool stbAllocated;
};
