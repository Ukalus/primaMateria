#ifndef LIGHT_H
#define LIGHT_H

#include "object3d.h"
#include <glbinding/gl/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace gl;

class Light {
public:
    Light();
    glm::vec3 lightPos;
    std::vector<GLint> lightPosUniforms;
    int lightStrength;
    void createUniform(Object3D &object3d);
    void update(float time);
};

#endif

