#pragma once

#include <glad/glad.h>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Log.h"

class Shader {
public:
    void compileAndLink(const char* vertexSource, const char* fragmentSource);
    void useProgram();
    void deleteProgram();
private:
    unsigned int compileShader(const char* data , unsigned int type);
    void createProgram(unsigned int vertexShader, unsigned int fragmentShader);
protected:
    unsigned int _programId;
};

class DefaultShader: public Shader {
public:
    DefaultShader();
    void setUniforms(glm::mat4 viewProjection, glm::mat4 modelTransform);
protected:
    const char* vertexSource = R"(
        #version 330 core

        layout (location = 0) in vec3 aPos;

        uniform mat4 viewProjection;
        uniform mat4 modelTransform;

        void main()
        {
            gl_Position =  viewProjection * modelTransform * vec4(aPos, 1.0);
        }
    )";

    const char* fragmentSource = R"(
        #version 330 core

        out vec4 FragColor;

        void main()
        {
            FragColor = vec4(1.0f, 1.0f, 1.0f,1.0f);
        }
    )";
};

class TextureShader: public Shader {
public:
    TextureShader();
    void setViewProjectionUniform(glm::mat4 viewProjection);
    void setModelTransformUniform(glm::mat4 modelTransform);
    void setTextureUniform(unsigned int textureSlot);
    void setHeightMapUniform(unsigned int textureSlot);
protected:
    const char* vertexSource = R"(
        #version 330 core

        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec3 normals;
        layout (location = 2) in vec2 texCoord;

        uniform mat4 viewProjection;
        uniform mat4 modelTransform;
        uniform sampler2D heightMap;
        out vec2 vTexCoord;

        void main()
        {

            vec4 heightMapColor = texture2D(heightMap, texCoord);
            vec3 N = normalize(normals);
            vec4 new_position = vec4(aPos, 1.0) + vec4(N * heightMapColor.r * 0.15 ,0);
            gl_Position = viewProjection * modelTransform * new_position;
            vTexCoord = texCoord;
        }
    )";

    const char* fragmentSource = R"(
        #version 330 core

        out vec4 FragColor;
        in vec2 vTexCoord;

        uniform sampler2D u_texture;

        void main()
        {
            vec4 texColor = texture2D(u_texture, vTexCoord);
            FragColor = texColor;
        }
    )";
};