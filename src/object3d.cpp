#include "object3d.h"
#include "shader.h"
#include <glbinding/gl/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace gl;

Object3D::Object3D(std::vector<float> n_vertices,std::vector<GLuint> n_indices, std::string n_name) {
    // 8 vertices with smooth normals (normalized average of corners)
    name = std::move(n_name);
    vertices = std::move(n_vertices);
    indices = std::move(n_indices);

    gl::glGenVertexArrays(1, &VAO);
    gl::glGenBuffers(1, &VBO);
    gl::glGenBuffers(1, &EBO);

    gl::glBindVertexArray(VAO);

    gl::glBindBuffer(gl::GL_ARRAY_BUFFER, VBO);
    gl::glBufferData(gl::GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), gl::GL_STATIC_DRAW);


    gl::glBindBuffer(gl::GL_ELEMENT_ARRAY_BUFFER, EBO);
    gl::glBufferData(gl::GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), gl::GL_STATIC_DRAW);
    

    // position attribute
    gl::glVertexAttribPointer(0, 3, gl::GL_FLOAT, gl::GL_FALSE, 6*sizeof(float), (void*)0);
    gl::glEnableVertexAttribArray(0);

    // normal attribute
    gl::glVertexAttribPointer(1, 3, gl::GL_FLOAT, gl::GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    gl::glEnableVertexAttribArray(1);

    gl::glBindVertexArray(0);
}

void Object3D::draw() {
    gl::glBindVertexArray(VAO);
    gl::glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), gl::GL_UNSIGNED_INT, 0);
    gl::glBindVertexArray(0);
}

void Object3D::initLocation(const Camera& camera) {
    modelLoc = gl::glGetUniformLocation(shaderProgram,"model");
    viewLoc = gl::glGetUniformLocation(shaderProgram,camera.viewName.c_str());
    projLoc = gl::glGetUniformLocation(shaderProgram,camera.projectionName.c_str());
}

void Object3D::updateLocation(glm::mat4 newLocation) {
    gl::glUseProgram(shaderProgram);
    gl::glUniformMatrix4fv(modelLoc, 1, gl::GL_FALSE, glm::value_ptr(newLocation));
}

void Object3D::loadShaders() {
    std::string vertSrc = loadFile("../shaders/default.vert");
    std::string fragSrc = loadFile("../shaders/default.frag");
    shaderProgram = createShaderProgram(vertSrc.c_str(),fragSrc.c_str());
}

