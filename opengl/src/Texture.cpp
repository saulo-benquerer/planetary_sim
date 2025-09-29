#include "Texture.h"

Texture::Texture(const std::string& filename) {
    stbi_set_flip_vertically_on_load(true);
    int width, height, bitsPerPixel;
    unsigned char* textureData = stbi_load(filename.c_str(), &width, &height, &bitsPerPixel, 0);
    if(!textureData) {
        LOG_ERROR("Failed to load texture: {0}", filename);
        return;
    }
    glGenTextures(1, &_textureId);
    glBindTexture(GL_TEXTURE_2D, _textureId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);   
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, textureData);
    glGenerateMipmap(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, 0);
    if(textureData)
        stbi_image_free(textureData);
}


Texture::~Texture() {
    glDeleteTextures(1, &_textureId);
}   

void Texture::bind(unsigned int textureSlot) {
    glActiveTexture(GL_TEXTURE0 + textureSlot);
    glBindTexture(GL_TEXTURE_2D, _textureId);
}

void Texture::unbind() {
    glBindTexture(GL_TEXTURE_2D, 0);
}