#pragma once

#include <glad/glad.h>
#include <vector>

struct VertexBufferElement {
    unsigned int type;
    unsigned int count;

    static unsigned int getSizeOfType(unsigned int type) {
        switch(type) {
            case GL_FLOAT: return 4;
            case GL_UNSIGNED_INT: return 4;
            case GL_UNSIGNED_BYTE: return 1;
        }
        return 0;
    }
};

class VertexBufferLayout{
public:
    VertexBufferLayout(): _stride(0) {};
    inline unsigned int getStride() const { return _stride; };
    inline const std::vector<VertexBufferElement>& getElements() const { return _elements; };

    void pushFloat(unsigned int count) {
        _elements.push_back({GL_FLOAT, count});
        _stride += count * VertexBufferElement::getSizeOfType(GL_FLOAT);
    }

    void pushUnsignedInt(unsigned int count) {
        _elements.push_back({GL_UNSIGNED_INT, count});
        _stride += count * VertexBufferElement::getSizeOfType(GL_UNSIGNED_INT);
    }
    
    void pushUnsignedChar(unsigned int count) {
        _elements.push_back({GL_UNSIGNED_BYTE, count});
        _stride += count * VertexBufferElement::getSizeOfType(GL_UNSIGNED_BYTE);
    }

private:
    std::vector<VertexBufferElement> _elements;
    unsigned int _stride;
};