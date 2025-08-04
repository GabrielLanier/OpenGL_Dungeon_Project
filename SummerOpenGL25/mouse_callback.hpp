#pragma once

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
// Declare globals if they're shared
extern float yaw;
extern float pitch;
extern float lastX;
extern float lastY;
extern bool firstMouse;
extern bool ignoreNextMouseDelta;


void mouse_callback(GLFWwindow* window, double xpos, double ypos);

void ResetCameraTo(glm::vec3 newPos, glm::vec3 target, GLFWwindow* window);

void UpdateYawPitchFromFront(const glm::vec3& front);