#ifndef OBJECT3D_H
#define OBJECT3D_H

#include <glbinding/gl/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "camera.h"

using namespace gl;

class Object3D {
public:
    Object3D(std::vector<float> n_vertices,std::vector<GLuint> n_indices, std::string name);
    std::vector<float> vertices;
    std::vector<GLuint> indices;
    void draw();
    void loadShaders();
    void initLocation(const Camera& camera);
    void updateLocation(glm::mat4 newLocation);
    void setVerts(float n_vertices[]);
    void setIndicies();
    
    std::string name;
    
    GLuint shaderProgram;
    
    GLuint modelLoc;
    GLuint viewLoc;
    GLuint projLoc;

private:
    GLuint VAO, VBO, EBO;
};

#endif
