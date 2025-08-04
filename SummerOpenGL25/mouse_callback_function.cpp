#include "mouse_callback.hpp"
#include <iostream>

// Reference to the external camera direction vector
#include "camera.hpp"  
#include "mouse_callback.hpp"


float lastX = 800.0f;  
float lastY = 600.0f;  
bool firstMouse = true;
bool ignoreNextMouseDelta = false; 


//camera values
glm::vec3 g_CameraPos = glm::vec3(200.0f, 70.0f, 15.0f);
glm::vec3 g_CameraFront = glm::normalize(glm::vec3(0.0f, 0.0f, 0.0f) - g_CameraPos);
glm::vec3 g_CameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

float yaw = glm::degrees(atan2(g_CameraFront.z, g_CameraFront.x));
float pitch = glm::degrees(asin(g_CameraFront.y));


void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    static float sensitivity = 0.1f;
   

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed: y-coordinates go from bottom to top
    lastX = xpos;
    lastY = ypos;

    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    g_CameraFront = glm::normalize(front);
}

void ResetCameraTo(glm::vec3 newPos, glm::vec3 target, GLFWwindow* window) {
    g_CameraPos = newPos;

    g_CameraFront = glm::normalize(target - newPos);

    yaw = glm::degrees(atan2(g_CameraFront.z, g_CameraFront.x));
    pitch = glm::degrees(asin(g_CameraFront.y));


    int width, height;
    glfwGetWindowSize(window, &width, &height);
    double centerX = width / 2.0;
    double centerY = height / 2.0;
    lastX = centerX;
    lastY = centerY;
    glfwSetCursorPos(window, centerX, centerY);
}
