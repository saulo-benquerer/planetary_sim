#pragma once 

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <functional>
#include <glm/glm.hpp>
#include "Event.h"
#include "Log.h"

class Window {
public:
    Window(int width = 1600, int height = 900, const char* title = "Blueprint");
    ~Window();
    void onUpdate();
    void setEventCallback(const std::function<void(Event&)> callback) { _windowData.eventCallback = callback; }
    static void errorCallback(int error, const char* description);
    unsigned int getWidth() const { return _windowData.width; }
	unsigned int getHeight() const { return _windowData.height; }
    float getTime() const { return (float)glfwGetTime(); }
    glm::vec2 getMousePosition();
    GLFWwindow* getGLFWwindow() const { return _window; }
private:
    GLFWwindow* _window;
    struct WindowData{
        std::string title;
        unsigned int width, height;
        std::function<void(Event&)> eventCallback;
    };

    WindowData _windowData;
};