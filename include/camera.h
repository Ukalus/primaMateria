#ifndef CAMERA_H
#define CAMERA_H

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <string>


class Camera {
public:
    Camera();
    void init();
    void updatePosition(float x, float y, float z); // relative movement
    void processInput(GLFWwindow* window, float deltaTime); // WASD + up/down

    glm::mat4 view;
    glm::mat4 projection;
    std::string viewName;
    std::string projectionName;

    // Camera vectors
    glm::vec3 position;
    glm::vec3 cameraFront;
    glm::vec3 cameraUp;

    // optional for mouse control
    float yaw;
    float pitch;
    float movementSpeed;
    float mouseSensitivity;
};

#endif

