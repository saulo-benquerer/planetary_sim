#include "Renderer.h"

Renderer::Renderer() {
}

void Renderer::drawMesh(Mesh* mesh, Material* material, glm::mat4 modelTransform) const {
    VertexArray vertexArray;
    VertexBuffer vertexBuffer(mesh->getVertices().data(), mesh->getVertices().size() * sizeof(float));
    IndexBuffer indexBuffer(mesh->getIndices().data(), mesh->getIndices().size());
    VertexBufferLayout layout;
    layout.pushFloat(3);
    layout.pushFloat(3);
    layout.pushFloat(2);
    vertexArray.addBuffer(vertexBuffer, layout);
    TextureShader* shader = material->getShader();
    shader->useProgram();
    shader->setViewProjectionUniform(_viewProjection);
    shader->setModelTransformUniform(modelTransform);
    indexBuffer.bind();
    glDrawElements(GL_TRIANGLES, indexBuffer.getCount(), GL_UNSIGNED_INT, 0);
}

void Renderer::beginScene(Camera* camera) {
    glClearColor(0.05f, 0.05f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    _viewProjection = camera->getViewProjectionMatrix();
}