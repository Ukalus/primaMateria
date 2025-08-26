#pragma once
#include <glbinding/gl/gl.h>
using namespace gl;

std::string loadFile(const std::string& path);
GLuint compileShader(GLenum type, const char* source);
GLuint createShaderProgram(const char* vertexSource, const char* fragmentSource);