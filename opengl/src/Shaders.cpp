#include "Shaders.h"

void Shader::compileAndLink(const char* vertexSource, const char* fragmentSource) {
    unsigned int vertexShader = compileShader(vertexSource, GL_VERTEX_SHADER);
    unsigned int fragmentShader = compileShader(fragmentSource, GL_FRAGMENT_SHADER);
    createProgram(vertexShader, fragmentShader);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Shader::useProgram() {
    glUseProgram(_programId);
}

void Shader::deleteProgram() {
    glDeleteProgram(_programId);
}

unsigned int Shader::compileShader(const char* data , unsigned int type) {
    unsigned int shaderId = glCreateShader(type);
    glShaderSource(shaderId, 1, &data, NULL);
    glCompileShader(shaderId);
    int success;
    char infoLog[512];
    glGetShaderiv(shaderId, GL_COMPILE_STATUS, &success);
    if (!success){
        glGetShaderInfoLog(shaderId, 512, NULL, infoLog);
        LOG_ERROR("Shader compilation failed: {0}", infoLog);
    }
    return shaderId;
}

void Shader::createProgram(unsigned int vertexShader, unsigned int fragmentShader) {
    _programId = glCreateProgram();
    glAttachShader(_programId, vertexShader);
    glAttachShader(_programId, fragmentShader);
    glLinkProgram(_programId);
    int success;
    char infoLog[512];
    glGetProgramiv(_programId, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(_programId, 512, NULL, infoLog);
        LOG_ERROR("Shader linking failed: {0}", infoLog);
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

////////////////////////////////////////// DefaultShader //////////////////////////////////////////

DefaultShader::DefaultShader() {
    compileAndLink(vertexSource, fragmentSource);
}

void DefaultShader::setUniforms(glm::mat4 viewProjection, glm::mat4 modelTransform) {
    unsigned int location = glGetUniformLocation(_programId, "viewProjection");
    if (location == -1) {
        LOG_ERROR("Default Shader: Uniform not found: viewProjection");
    } else {
        glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(viewProjection));
    }
    location = glGetUniformLocation(_programId, "modelTransform");
    if (location == -1) {
        LOG_ERROR("Default Shader: Uniform not found: modelTransform");
    } else {
        glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(modelTransform));
    }
}

////////////////////////////////////////// TextureShader //////////////////////////////////////////

TextureShader::TextureShader() {
    compileAndLink(vertexSource, fragmentSource);
}

void TextureShader::setViewProjectionUniform(glm::mat4 viewProjection) {
    unsigned int viewProjectionLocation = glGetUniformLocation(_programId, "viewProjection");
    if (viewProjectionLocation == -1) {
        LOG_ERROR("Texture Shader: Uniform not found: viewProjection");
    } else {
        glUniformMatrix4fv(viewProjectionLocation, 1, GL_FALSE, glm::value_ptr(viewProjection));
    }
}

void TextureShader::setModelTransformUniform(glm::mat4 modelTransform) {
    unsigned int modelTransformLocation = glGetUniformLocation(_programId, "modelTransform");
    if (modelTransformLocation == -1) {
        LOG_ERROR("Texture Shader: Uniform not found: modelTransform");
    } else {
        glUniformMatrix4fv(modelTransformLocation, 1, GL_FALSE, glm::value_ptr(modelTransform));
    }
}

void TextureShader::setTextureUniform(unsigned int textureSlot) {
    unsigned int textureLocation = glGetUniformLocation(_programId, "u_texture");
    if (textureLocation == -1) {
        LOG_ERROR("Texture Shader: Uniform not found: u_texture");
    } else {
        glUniform1i(textureLocation, textureSlot);
    }
}

void TextureShader::setHeightMapUniform(unsigned int textureSlot) {
    unsigned int textureLocation = glGetUniformLocation(_programId, "heightMap");
    if (textureLocation == -1) {
        LOG_ERROR("Texture Shader: Uniform not found: heightMap");
    } else {
        glUniform1i(textureLocation, textureSlot);
    }
}