#pragma once

#include <memory>
#include "Shaders.h"
#include "Texture.h"

class Material {
public:
    Material(std::string texture,std::string heightMap);
    TextureShader* getShader() const { return _shader.get(); }
private:
    std::unique_ptr<TextureShader> _shader;
    std::unique_ptr<Texture> _texture;
    std::unique_ptr<Texture> _heightMap;
};