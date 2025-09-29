#pragma once

#include "Camera.h"
#include "VertexArray.h"
#include "IndexBuffer.h"
#include "Mesh.h"
#include "Material.h"
#include <glm/glm.hpp>

class Renderer {
public: 
    Renderer();
    void drawMesh(Mesh* mesh, Material* material, glm::mat4 modelTransform) const;
    void beginScene(Camera* camera);
private:
    glm::mat4 _viewProjection;
};