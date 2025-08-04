#pragma once
#include <glm/glm.hpp>

#include <vector>
#include <list>
#include <string>
#include <random>
#include <iostream>

#include "keyboard_callback.hpp"

extern std::list<glm::vec3> freeCoords;

extern std::vector<glm::vec3> plantCoords;

extern std::vector<glm::vec3> skellyCoords;

extern std::vector<glm::vec3> crystalCoords;

void dungeonFrameBuilder(float centerX, float centerZ, float yLevel, float objLength, float objWidth, float objHeight, std::vector<std::string> map, std::vector<cMeshObject*>& storage);

void createRoof(std::string modelName, float objLength, float objWidth, float objHeight, cMeshObject* floor, std::vector<cMeshObject*>& storage);

void createWall(std::string modelName, float x, float y, float z, float orientationY, std::vector<cMeshObject*>& storage);

void createPlantCluster(float objLength, float objWidth, float objHeight, cMeshObject* floor, std::vector<cMeshObject*>& storage);

void propPlacer(std::vector<cMeshObject*>& storage);

void createOuterTorch(cMeshObject* floor, std::string direction, std::vector<cMeshObject*>& storage);          
void createInnerTorch(cMeshObject* floor, std::string direction, std::vector<cMeshObject*>& storage);

void createCrystal(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage);


void createBarrel(glm::vec3 point, std::vector<cMeshObject*>& storage);

void createBottle(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage);           // bottles
void createCandle(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage);          // barrel 1
void createCandelabra(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage);      // barrel 2
void createBag(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage);             // barrel 3
void createCup(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage);             // barrel 6
void createBottleCandle(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage);    // floor
void createLantern(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage);

void createDeadBody(glm::vec3 point, std::vector<cMeshObject*>& storage);
void createSkeletonCage(glm::vec3 point, std::vector<cMeshObject*>& storage);
