#pragma once

#include <string>
#include <glad/glad.h>
#include <stb_image.h>
#include "Log.h"

class Texture {
public: 
    Texture(const std::string& filename);
    ~Texture();
    void bind(unsigned int textureSlot = 0);
    void unbind();
    inline unsigned int getTextureId() const { return _textureId; };
private:
    unsigned int _textureId;
};