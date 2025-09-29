#pragma once

enum class EventType {
    None = 0,
    WindowClose, WindowResize, WindowFocus, WindowLostFocus, WindowMoved,
    KeyPressed, KeyReleased, KeyTyped,
    MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled
};

class Event {
public:
    virtual EventType getType() const = 0;
    virtual const char* getName() const = 0;
private:
    EventType type;
    bool handled = false;
};

class WindowCloseEvent : public Event {
public:
    EventType getType() const override { return EventType::WindowClose; }
    const char* getName() const override { return "WindowCloseEvent"; }
};

class WindowResizeEvent : public Event {
public:
    WindowResizeEvent(int width, int height) : width(width), height(height) {}
    EventType getType() const override { return EventType::WindowResize; }
    const char* getName() const override { return "WindowResizeEvent"; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
private:
    int width, height;
};  

class WindowFocusEvent : public Event {
public:
    EventType getType() const override { return EventType::WindowFocus; }    
    const char* getName() const override { return "WindowFocusEvent"; }
};

class WindowLostFocusEvent : public Event {
public:
    EventType getType() const override { return EventType::WindowLostFocus; }
    const char* getName() const override { return "WindowLostFocusEvent"; }
};

class WindowMovedEvent : public Event {
public:
    WindowMovedEvent(int x, int y) : x(x), y(y) {}
    EventType getType() const override { return EventType::WindowMoved; }
    const char* getName() const override { return "WindowMovedEvent"; }
    int getX() const { return x; }
    int getY() const { return y; }
private:
    int x, y;
};

class KeyPressedEvent : public Event {
public:
    KeyPressedEvent(int keyCode, int repeatCount) : keyCode(keyCode), repeatCount(repeatCount) {}
    EventType getType() const override { return EventType::KeyPressed; }
    const char* getName() const override { return "KeyPressedEvent"; }
    int getKeyCode() const { return keyCode; }
    int getRepeatCount() const { return repeatCount; }
private:
    int keyCode, repeatCount;
};

class KeyReleasedEvent : public Event {
public:
    KeyReleasedEvent(int keyCode) : keyCode(keyCode) {}
    EventType getType() const override { return EventType::KeyReleased; }
    const char* getName() const override { return "KeyReleasedEvent"; }
    int getKeyCode() const { return keyCode; }
private:
    int keyCode;
};

class KeyTypedEvent : public Event {
public:
    KeyTypedEvent(unsigned int keycode) : keycode(keycode) {}
    EventType getType() const override { return EventType::KeyTyped; }
    const char* getName() const override { return "KeyTypedEvent"; }
    unsigned int getKeycode() const { return keycode; }
private:
    unsigned int keycode;
};

class MouseButtonPressedEvent : public Event { 
public:
    MouseButtonPressedEvent(int button) : button(button) {}
    EventType getType() const override { return EventType::MouseButtonPressed; }
    const char* getName() const override { return "MouseButtonPressedEvent"; }
    int getButton() const { return button; }
private:
    int button;
};

class MouseButtonReleasedEvent : public Event {
public:
    MouseButtonReleasedEvent(int button) : button(button) {}
    EventType getType() const override { return EventType::MouseButtonReleased; }
    const char* getName() const override { return "MouseButtonReleasedEvent"; }
    int getButton() const { return button; }
private:
    int button;
};

class MouseMovedEvent : public Event {
public:
    MouseMovedEvent(float x, float y) : x(x), y(y) {}
    EventType getType() const override { return EventType::MouseMoved; }
    const char* getName() const override { return "MouseMovedEvent"; }
    float getX() const { return x; }
    float getY() const { return y; }
private:
    float x, y;
};

class MouseScrolledEvent : public Event {
public:
    MouseScrolledEvent(float offsetX, float offsetY) : offsetX(offsetX), offsetY(offsetY) {}
    EventType getType() const override { return EventType::MouseScrolled; }
    const char* getName() const override { return "MouseScrolledEvent"; }
    float getOffsetX() const { return offsetX; }
    float getOffsetY() const { return offsetY; }
private:
    float offsetX, offsetY;
};