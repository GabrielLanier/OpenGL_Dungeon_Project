#pragma once
#include "GlobalOpenGL.h"
#include <glm/glm.hpp>
#include <glm/vec3.hpp>
#include <vector>
#include <iostream>
#include <fstream>
#include "cMeshObject.h"
#include "cLightManager.h"
#include "camera.hpp"
#include "mouse_callback.hpp"
#include "CreationFunctions.hpp"


extern std::vector<cMeshObject*> g_pMeshesToDraw;
extern cLightManager* g_pLights;
extern bool sun;

