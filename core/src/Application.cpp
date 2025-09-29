#include "Application.h"

Application::Application() {
    _window.setEventCallback(std::bind(&Application::onEvent, this, std::placeholders::_1));
    _camera = std::make_unique<Camera>(50.0f, 1.778f, 0.1f, 100.0f);
    _camera->setPosition(glm::vec3(0.0f, 0.0f, 2.0f));
    _renderer = std::make_unique<Renderer>();
    _material = std::make_unique<Material>("earth2048.bmp", "heightmap.jpg");
}

Application::~Application() {
    // Clean up application resources, if any
}
/*
    Função que trata os eventos recebidos pela janela.
*/
void Application::onEvent(Event& event) {
    if (event.getType() == EventType::WindowClose) {
        _running = false;
    }
    if(event.getType() == EventType::KeyPressed) {
        KeyPressedEvent& keyEvent = static_cast<KeyPressedEvent&>(event);
        if (keyEvent.getKeyCode() == GLFW_KEY_ESCAPE) {
            _running = false;
        }
        if (keyEvent.getKeyCode() == GLFW_KEY_LEFT) {
            _camera->setPosition(_camera->getPosition() + glm::vec3(-_cameraSpeed * _deltaTime, 0.0f, 0.0f));
        }
        if (keyEvent.getKeyCode() == GLFW_KEY_RIGHT) {
            _camera->setPosition(_camera->getPosition() + glm::vec3(_cameraSpeed * _deltaTime, 0.0f, 0.0f));
        }
        if (keyEvent.getKeyCode() == GLFW_KEY_DOWN) {
            _camera->setPosition(_camera->getPosition() + glm::vec3(-0.0f, -_cameraSpeed * _deltaTime, 0.0f));
        }
        if (keyEvent.getKeyCode() == GLFW_KEY_UP) {
            _camera->setPosition(_camera->getPosition() + glm::vec3(-0.0f, _cameraSpeed * _deltaTime, 0.0f));
        }
    }
    if(event.getType() == EventType::WindowResize) {
        WindowResizeEvent& resizeEvent = static_cast<WindowResizeEvent&>(event);
        glViewport(0, 0, resizeEvent.getWidth(), resizeEvent.getHeight());
        _camera->setProjection(60.0f, (float)resizeEvent.getWidth() / (float)resizeEvent.getHeight(), 0.1f, 100.0f);
    }
    if(event.getType() == EventType::MouseButtonPressed) {
        MouseButtonPressedEvent& mouseEvent = static_cast<MouseButtonPressedEvent&>(event);
        if(mouseEvent.getButton() == GLFW_MOUSE_BUTTON_LEFT) {
            _mousePosition = _window.getMousePosition();
        } 
    }
    if(event.getType() == EventType::MouseMoved) {
        MouseMovedEvent& mouseEvent = static_cast<MouseMovedEvent&>(event);
        if(_mousePosition.x != 0.0f && _mousePosition.y != 0.0f) {
            float offsetX = mouseEvent.getX() - _mousePosition.x;
            float offsetY = mouseEvent.getY() - _mousePosition.y;
            _camera->setRotation(glm::vec2(offsetX * _deltaTime, offsetY * _deltaTime));
            _mousePosition = glm::vec2(mouseEvent.getX(), mouseEvent.getY());
        }
    }
    if(event.getType() == EventType::MouseButtonReleased) {
        MouseButtonReleasedEvent& mouseEvent = static_cast<MouseButtonReleasedEvent&>(event);
        if(mouseEvent.getButton() == GLFW_MOUSE_BUTTON_LEFT) {
            _mousePosition = glm::vec2(0.0f, 0.0f);
        } 
    }
    // Additional event handling can be added here
}

void Application::onUpdate() {
    Sphere mesh(0.8f, 180, 180);
    float currentFrameTime = _window.getTime();
    _deltaTime = currentFrameTime - _lastFrameTime;
    glm::mat4 modelTransform = glm::rotate(glm::mat4(1.0f), glm::radians(60.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    //modelTransform = glm::rotate(modelTransform, glm::radians(3.14f * _lastFrameTime), glm::vec3(0.0f, 0.0f, 1.0f));
    _renderer->beginScene(_camera.get());
    _renderer->drawMesh(&mesh, _material.get(), modelTransform);
    _window.onUpdate();
    _lastFrameTime = currentFrameTime;
}   