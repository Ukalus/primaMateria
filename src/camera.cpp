#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <GLFW/glfw3.h>

Camera::Camera() {
    viewName = "view";
    projectionName = "projection";

    position = glm::vec3(0.0f, -4.0f, -20.0f);
    cameraFront = glm::vec3(0.0f, 0.0f, 1.0f);
    cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

    yaw = -90.0f;
    pitch = 0.0f;
    movementSpeed = 5.0f;
    mouseSensitivity = 0.1f;

    view = glm::lookAt(position, position + cameraFront, cameraUp);
    projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
}

void Camera::updatePosition(float x, float y, float z) {
    glm::vec3 cameraRight = glm::normalize(glm::cross(cameraFront, cameraUp));
    position += cameraFront * z;
    position += cameraRight * x;
    position += cameraUp * y;

    view = glm::lookAt(position, position + cameraFront, cameraUp);
}

void Camera::processInput(GLFWwindow* window, float deltaTime) {
    float velocity = movementSpeed * deltaTime;
    glm::vec3 cameraRight = glm::normalize(glm::cross(cameraFront, cameraUp));

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        position += cameraFront * velocity;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        position -= cameraFront * velocity;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        position -= cameraRight * velocity;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        position += cameraRight * velocity;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        position += cameraUp * velocity;
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        position -= cameraUp * velocity;

    // Update view matrix
    view = glm::lookAt(position, position + cameraFront, cameraUp);
}
