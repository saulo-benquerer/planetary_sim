#include "Sphere.h"

Sphere::Sphere(float radius, unsigned int sectorCount, unsigned int stackCount)
    : Mesh(), _radius(radius), _sectorCount(sectorCount), _stackCount(stackCount) {
    buildMesh();
}

void Sphere::buildMesh() {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    const float PI = acos(-1.0f);
    float inverseRadius = 1.0f / _radius;

    for(unsigned int i = 0; i <= _stackCount; ++i) {
        float stackAngle = PI / 2 - i * (PI / _stackCount); // from pi/2 to -pi/2
        float xy = _radius * cosf(stackAngle); // r * cos(u)
        float z = _radius * sinf(stackAngle);  // r * sin(u)
        

        for(unsigned int j = 0; j <= _sectorCount; ++j) {
            float sectorAngle = j * (2 * PI / _sectorCount); // from 0 to 2pi

            float x = xy * cosf(sectorAngle); // r * cos(u) * cos(v)
            float y = xy * sinf(sectorAngle); // r * cos(u) * sin(v)

            float s = (float)j / _sectorCount; // u
            float t = (float)i / _stackCount;  // v

            float nx = x * inverseRadius;
            float ny = y * inverseRadius;
            float nz = z * inverseRadius;
            
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);
            vertices.push_back(nx);
            vertices.push_back(ny);
            vertices.push_back(nz);
            vertices.push_back(s);
            vertices.push_back(t);
        }
    }

    for(unsigned int i = 0; i < _stackCount; ++i) {
        unsigned int k1 = i * (_sectorCount + 1);     // beginning of current stack
        unsigned int k2 = k1 + _sectorCount + 1;      // beginning of next stack

        for(unsigned int j = 0; j < _sectorCount; ++j, ++k1, ++k2) {
            if(i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            if(i != (_stackCount - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    this->setVertices(vertices);
    this->setIndices(indices);
}