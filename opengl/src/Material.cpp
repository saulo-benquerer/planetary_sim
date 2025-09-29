#include "Material.h"

Material::Material(std::string texture, std::string heightMap) {
    _shader = std::make_unique<TextureShader>();
    _shader->useProgram();
    _heightMap = std::make_unique<Texture>(heightMap);
    _texture = std::make_unique<Texture>(texture);
    _heightMap.get()->bind(0);
    _texture.get()->bind(1);
    _shader->setHeightMapUniform(0);
    _shader->setTextureUniform(1); 
}