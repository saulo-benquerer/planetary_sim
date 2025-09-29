#pragma once

#include <memory>
#include <glm/glm.hpp>
#include "Event.h"
#include "Window.h"
#include "Camera.h"
#include "Renderer.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "Material.h"
#include "Sphere.h"

class Application {
public:
    Application();
    ~Application();
    void onEvent(Event& event);
    void onUpdate();
    bool isRunning() const { return _running; }
    Window& getWindow() { return _window; }
    float getDeltaTime() const { return _deltaTime; }
private:
    Window _window;
    std::unique_ptr<Camera> _camera;
    std::unique_ptr<Renderer> _renderer;
    std::unique_ptr<Material> _material;
    glm::vec2 _mousePosition;
    bool _running = true;
    float _deltaTime = 0.0f, _lastFrameTime = 0.0f;
    float _cameraSpeed = 2.5f;
};
