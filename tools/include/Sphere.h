#pragma once

#include "Mesh.h"
#include  <glm/glm.hpp>

class Sphere: public Mesh {
public: 
    Sphere(float radius, unsigned int sectorCount = 36, unsigned int stackCount = 18);
    ~Sphere() = default;
private:
    void buildMesh();
    float _radius;
    unsigned int _sectorCount, _stackCount;
};