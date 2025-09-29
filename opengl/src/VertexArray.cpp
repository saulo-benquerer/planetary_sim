#include "VertexArray.h"

VertexArray::VertexArray() {
    glGenVertexArrays(1, &_rendererId);
} 

VertexArray::~VertexArray() {
    glDeleteVertexArrays(1, &_rendererId);
}   

void VertexArray::addBuffer(const VertexBuffer& vertexBuffer, const VertexBufferLayout& layout) {
    bind();
    vertexBuffer.bind();
    const auto& elements = layout.getElements();
    unsigned int offset = 0;
    for (unsigned int i = 0; i < elements.size(); i++) {
        const auto& element = elements[i];
        glEnableVertexAttribArray(i);
        glVertexAttribPointer(i, element.count, element.type, GL_FALSE, layout.getStride(), (const void*)offset);
        offset += element.count * VertexBufferElement::getSizeOfType(element.type); 
    }
}



void VertexArray::bind() const {
    glBindVertexArray(_rendererId);
}   

void VertexArray::unbind() const {
    glBindVertexArray(0);
}
