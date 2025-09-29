#include "Window.h"

void glDebugOutput(GLenum source, 
                    GLenum type, 
                    unsigned int id, 
                    GLenum severity, 
                    GLsizei length, 
                    const char *message, 
                    const void *userParam)
{
    // ignore non-significant error/warning codes
    if(id == 131169 || id == 131185 || id == 131218 || id == 131204) return; 

    LOG_INFO("Debug message ({0}): {1}", id, message);
    switch (source)
    {
        case GL_DEBUG_SOURCE_API:             LOG_INFO("Source: API"); break;
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM:   LOG_INFO("Source: Window System"); break;
        case GL_DEBUG_SOURCE_SHADER_COMPILER: LOG_INFO("Source: Shader Compiler"); break;
        case GL_DEBUG_SOURCE_THIRD_PARTY:     LOG_INFO("Source: Third Party"); break;
        case GL_DEBUG_SOURCE_APPLICATION:     LOG_INFO("Source: Application"); break;
        case GL_DEBUG_SOURCE_OTHER:           LOG_INFO("Source: Other"); break;
    } 

    switch (type)
    {
        case GL_DEBUG_TYPE_ERROR:               LOG_INFO("Type: Error"); break;
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: LOG_INFO("Type: Deprecated Behaviour"); break;
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  LOG_INFO("Type: Undefined Behaviour"); break; 
        case GL_DEBUG_TYPE_PORTABILITY:         LOG_INFO("Type: Portability"); break;
        case GL_DEBUG_TYPE_PERFORMANCE:         LOG_INFO("Type: Performance"); break;
        case GL_DEBUG_TYPE_MARKER:              LOG_INFO("Type: Marker"); break;
        case GL_DEBUG_TYPE_PUSH_GROUP:          LOG_INFO("Type: Push Group"); break;
        case GL_DEBUG_TYPE_POP_GROUP:           LOG_INFO("Type: Pop Group"); break;
        case GL_DEBUG_TYPE_OTHER:               LOG_INFO("Type: Other"); break;
    }
    
    switch (severity)
    {
        case GL_DEBUG_SEVERITY_HIGH:         LOG_ERROR("Severity: high"); break;
        case GL_DEBUG_SEVERITY_MEDIUM:       LOG_WARN("Severity: medium"); break;
        case GL_DEBUG_SEVERITY_LOW:          LOG_INFO("Severity: low"); break;
        case GL_DEBUG_SEVERITY_NOTIFICATION: LOG_TRACE("Severity: notification"); break;
    } 
}

Window::Window(int width, int height, const char* title) {
	_windowData.width = width;
	_windowData.height = height;
    _windowData.title = title;
    // glfw: initialize and configure
    glfwInit();
    glfwSetErrorCallback(errorCallback);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    _window = glfwCreateWindow(width, height, title, NULL, NULL);

    if (_window == NULL) {
        LOG_ERROR("Failed to create GLFW window");
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(_window);
    // glad: load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        LOG_ERROR("Failed to initialize GLAD");
        return;
    }

    int flags; glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    if (flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); 
        glDebugMessageCallback(glDebugOutput, nullptr);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    } 

    glfwSetWindowUserPointer(_window, &_windowData);
    // Set GLFW callbacks
    glfwSetWindowSizeCallback(_window, [](GLFWwindow* window, int width, int height) {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
        data.width = width;
        data.height = height;

        WindowResizeEvent event(width, height);
        data.eventCallback(event);
    });

    glfwSetWindowCloseCallback(_window, [](GLFWwindow* window) {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
        WindowCloseEvent event;
        data.eventCallback(event);
    });

    glfwSetKeyCallback(_window, [](GLFWwindow* window, int key, int scancode, int action, int mods) {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        switch (action)
        {
            case GLFW_PRESS:
            {
                KeyPressedEvent event(key, 0);
                data.eventCallback(event);
                break;
            }
            case GLFW_RELEASE:
            {
                KeyReleasedEvent event(key);
                data.eventCallback(event);
                break;
            }
            case GLFW_REPEAT:
            {
                KeyPressedEvent event(key, true);
                data.eventCallback(event);
                break;
            }
        }
    });

    glfwSetCharCallback(_window, [](GLFWwindow* window, unsigned int keycode) {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        KeyTypedEvent event(keycode);
        data.eventCallback(event);
    });

    glfwSetMouseButtonCallback(_window, [](GLFWwindow* window, int button, int action, int mods) {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        switch (action)
        {
            case GLFW_PRESS:
            {
                MouseButtonPressedEvent event(button);
                data.eventCallback(event);
                break;
            }
            case GLFW_RELEASE:
            {
                MouseButtonReleasedEvent event(button);
                data.eventCallback(event);
                break;
            }
        }
    });

    glfwSetScrollCallback(_window, [](GLFWwindow* window, double xOffset, double yOffset) {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        MouseScrolledEvent event((float)xOffset, (float)yOffset);
        data.eventCallback(event);
    });

    glfwSetCursorPosCallback(_window, [](GLFWwindow* window, double xPos, double yPos){
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        MouseMovedEvent event((float)xPos, (float)yPos);
        data.eventCallback(event);
    });
}

Window::~Window() {
    glfwDestroyWindow(_window);
    glfwTerminate();
}

void Window::errorCallback(int error, const char* description) {
    LOG_ERROR("GLFW ERROR ({0}): {1}", error, description);
}

void Window::onUpdate() {
    glfwSwapBuffers(_window);
    glfwPollEvents();
}

glm::vec2 Window::getMousePosition() {
    double xpos, ypos;
    glfwGetCursorPos(_window, &xpos, &ypos);
    return glm::vec2((float)xpos, (float)ypos);
}