#pragma once

#include <vector>

class Mesh {
public:
    Mesh() = default;
    Mesh(const std::vector<float>& vertices, const std::vector<unsigned int>& indices)
        : _vertices(vertices), _indices(indices) {}
    void setVertices(const std::vector<float>& vertices) { _vertices = vertices; };
    const std::vector<float>& getVertices() const { return _vertices; }
    void setIndices(const std::vector<unsigned int>& indices) { _indices = indices;};
    const std::vector<unsigned int>& getIndices() const { return _indices; }
private:
    std::vector<float> _vertices;
    std::vector<unsigned int> _indices;
};