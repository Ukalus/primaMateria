#include "light.h"
#include "object3d.h"


Light::Light() {
    lightPos = glm::vec3(2.0f, 4.0f, 1.0f);// your light coordinates
}
void Light::createUniform(Object3D& object3d) {
    lightPosUniforms.push_back(glGetUniformLocation(object3d.shaderProgram, "lightPos"));
}

void Light::update(float time) {
    // move left/right along the X axis
    lightPos.x = sin(time) * 5.0f;  // amplitude = 5
    lightPos.y = 4.0f;              // keep it high
    lightPos.z = 1.0f;              // fixed depth
    for (GLint loc : lightPosUniforms) {
        glUniform3fv(loc, 1, glm::value_ptr(lightPos));
    }
}