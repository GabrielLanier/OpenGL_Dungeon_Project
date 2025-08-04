#include "GlobalOpenGL.h"
#include "keyboard_callback.hpp"

unsigned int g_selectedObjectIndex = 0;
unsigned int g_selectedLightIndex = 0;

bool sun = false;

float cameraSpeed = 3.0f;

bool isShiftDown(int mods)
{
    if ((mods & GLFW_MOD_SHIFT) == GLFW_MOD_SHIFT)
    {
        return true;
    }

    return false;
}

bool isCtlDown(int mods)
{
    if ((mods & GLFW_MOD_CONTROL) == GLFW_MOD_CONTROL)
    {
        return true;
    }

    return false;
}

bool isAltDown(int mods)
{
    if ((mods & GLFW_MOD_ALT) == GLFW_MOD_ALT)
    {
        return true;
    }

    return false;
}

bool areAnyModifiersDown(int mods)
{
    if (isShiftDown(mods) || isCtlDown(mods) || isAltDown(mods))
    {
        return true;
    }

    return false;
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);

    const float camera_speed = 0.5f;
    const float object_move_speed = 3.5f;
    const float object_rotation_speed = 0.01f;

    if ((mods & GLFW_MOD_CONTROL) == GLFW_MOD_CONTROL)
    {
        if (key == GLFW_KEY_A)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].position.x += object_move_speed;
        }

        if (key == GLFW_KEY_D)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].position.x -= object_move_speed;
        }

        if (key == GLFW_KEY_Q)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].position.y += object_move_speed;
        }

        if (key == GLFW_KEY_E)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].position.y -= object_move_speed;
        }

        if (key == GLFW_KEY_W)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].position.z += object_move_speed;
        }

        if (key == GLFW_KEY_S)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].position.z -= object_move_speed;
        }

        if (key == GLFW_KEY_1)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].atten.y *= 0.99;
        }

        if (key == GLFW_KEY_2)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].atten.y *= 1.01;
        }

        if (key == GLFW_KEY_3)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].atten.z *= 0.5;
        }

        if (key == GLFW_KEY_4)
        {
            ::g_pLights->theLights[::g_selectedLightIndex].atten.z *= 1.01;
        }

        if (key == GLFW_KEY_P && action == GLFW_RELEASE)
        {
            if (::g_selectedLightIndex >= cLightManager::NUMBEROFLIGHTS - 1)
            {
                ::g_selectedLightIndex = 0;
            }
            else
            {
                ++::g_selectedLightIndex;
            }
        }

        if (key == GLFW_KEY_O && action == GLFW_RELEASE)
        {
            if (::g_selectedLightIndex == 0)
            {
                ::g_selectedLightIndex = cLightManager::NUMBEROFLIGHTS - 1;
            }
            else
            {
                --::g_selectedLightIndex;
            }
        }

        if (key == GLFW_KEY_ENTER && action == GLFW_RELEASE)
        {
            std::ofstream lightFile("my_lights.scene");

            lightFile << cLightManager::NUMBEROFLIGHTS << std::endl;

            for (int i = 0; i < cLightManager::NUMBEROFLIGHTS; i++) {
                auto& light = g_pLights->theLights[i];
                lightFile << light.position.x << " " << light.position.y << " " << light.position.z << " " << light.position.w << std::endl;
                lightFile << light.diffuse.r << " " << light.diffuse.g << " " << light.diffuse.b << " " << light.diffuse.a << std::endl;
                lightFile << light.specular.r << " " << light.specular.g << " " << light.specular.b << " " << light.specular.a << std::endl;
                lightFile << light.atten.r << " " << light.atten.g << " " << light.atten.b << " " << light.atten.a << std::endl;
                lightFile << light.direction.x << " " << light.direction.y << " " << light.direction.z << " " << light.direction.w << std::endl;
                lightFile << light.param1.x << " " << light.param1.y << " " << light.param1.z << " " << light.param1.w << std::endl;
                lightFile << light.param2.x << " " << light.param2.y << " " << light.param2.z << " " << light.param2.w << std::endl;
            }

            lightFile.close();
        }

        if (key == GLFW_KEY_L && action == GLFW_RELEASE)
        {
            std::ifstream lightFile("my_lights.scene");

            if (!lightFile.is_open())
            {
                std::cout << "Did not open light scene file!" << std::endl;
                return;
            }

            int lightsInScene = 0;
            lightFile >> lightsInScene;

            for (int i = 0; i < lightsInScene; i++) {
                auto& light = g_pLights->theLights[i];
                lightFile >> light.position.x >> light.position.y >> light.position.z >> light.position.w;
                lightFile >> light.diffuse.r >> light.diffuse.g >> light.diffuse.b >> light.diffuse.a;
                lightFile >> light.specular.r >> light.specular.g >> light.specular.b >> light.specular.a;
                lightFile >> light.atten.r >> light.atten.g >> light.atten.b >> light.atten.a;
                lightFile >> light.direction.x >> light.direction.y >> light.direction.z >> light.direction.w;
                lightFile >> light.param1.x >> light.param1.y >> light.param1.z >> light.param1.w;
                lightFile >> light.param2.x >> light.param2.y >> light.param2.z >> light.param2.w;
            }

            lightFile.close();
        }


        if (key == GLFW_KEY_V && action == GLFW_RELEASE)
        {
            if (g_pLights->theLights[g_selectedLightIndex].param2.x == 1.0)
                g_pLights->theLights[g_selectedLightIndex].param2.x = 0.0;

            else
                g_pLights->theLights[g_selectedLightIndex].param2.x = 1.0;

            std::cout << "Light " << g_selectedLightIndex << " param2.x: "
                << g_pLights->theLights[g_selectedLightIndex].param2.x << std::endl;
        }

    }

    if ((mods & GLFW_MOD_SHIFT) == GLFW_MOD_SHIFT)
    {
        if (key == GLFW_KEY_A)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->position.x += object_move_speed;
        }

        if (key == GLFW_KEY_D)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->position.x -= object_move_speed;
        }

        if (key == GLFW_KEY_W)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->position.z += object_move_speed;
        }

        if (key == GLFW_KEY_S)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->position.z -= object_move_speed;
        }

        if (key == GLFW_KEY_Q)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->orientation.y += object_rotation_speed;
        }

        if (key == GLFW_KEY_E)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->orientation.y -= object_rotation_speed;

        }

        if (key == GLFW_KEY_Z)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->orientation.x += object_rotation_speed;
        }

        if (key == GLFW_KEY_X)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->orientation.x -= object_rotation_speed;
        }

        if (key == GLFW_KEY_U)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->scale += 5.0;
        }

        if (key == GLFW_KEY_I)
        {
            ::g_pMeshesToDraw[::g_selectedObjectIndex]->scale -= 5.0;
        }

        if (key == GLFW_KEY_P && action == GLFW_RELEASE)
        {
            if (::g_selectedObjectIndex >= ::g_pMeshesToDraw.size() - 1)
            {
                ::g_selectedObjectIndex = 0;
            }
            else
            {
                ++::g_selectedObjectIndex;
            }
        }

        if (key == GLFW_KEY_O && action == GLFW_RELEASE)
        {
            if (::g_selectedObjectIndex == 0)
            {
                ::g_selectedObjectIndex = ::g_pMeshesToDraw.size() - 1;
            }
            else
            {
                --::g_selectedObjectIndex;
            }
        }

        if (key == GLFW_KEY_ENTER && action == GLFW_RELEASE)
        {
            std::ofstream meshFile("my_meshes.scene");

            meshFile << ::g_pMeshesToDraw.size() << std::endl;

            for (int index = 0; index != ::g_pMeshesToDraw.size(); index++)
            {
                cMeshObject* mesh = ::g_pMeshesToDraw[index];

                meshFile << mesh->meshFileName << std::endl;
                meshFile << mesh->position.x << " " << mesh->position.y << " " << mesh->position.z << std::endl;
                meshFile << mesh->orientation.x << " " << mesh->orientation.y << " " << mesh->orientation.z << std::endl;
                meshFile << mesh->scale << std::endl;
            }

            meshFile.close();
        }



        if (key == GLFW_KEY_L && action == GLFW_RELEASE)
        {
            std::ifstream meshFile("my_meshes.scene");

            if (!meshFile.is_open())
            {
                std::cout << "Did not open mesh scene file!" << std::endl;
                return;
            }

            for (auto ptr : ::g_pMeshesToDraw) {
                delete ptr;
            }
            ::g_pMeshesToDraw.clear();

            int meshesInScene = 0;
            meshFile >> meshesInScene;

            for (int index = 0; index != meshesInScene; index++)
            {
                cMeshObject* pNewObject = new cMeshObject();

                meshFile >> pNewObject->meshFileName;
                meshFile >> pNewObject->position.x >> pNewObject->position.y >> pNewObject->position.z;
                meshFile >> pNewObject->orientation.x >> pNewObject->orientation.y >> pNewObject->orientation.z;
                meshFile >> pNewObject->scale;

                ::g_pMeshesToDraw.push_back(pNewObject);
            }

            meshFile.close();
        }


        if (key == GLFW_KEY_PERIOD && action == GLFW_RELEASE)
        {
            const auto& currentObject = ::g_pMeshesToDraw[::g_selectedObjectIndex];

            std::cout << "Object " << g_selectedObjectIndex + 1 << std::endl;
            std::cout << " Position: ("
                << currentObject->position.x << ", "
                << currentObject->position.y << ", "
                << currentObject->position.z << ")"
                << std::endl;
            std::cout << "Orientation: ("
                << currentObject->orientation.x << ", "
                << currentObject->orientation.y << ", "
                << currentObject->orientation.z << ")"
                << std::endl;
        }

        if (key == GLFW_KEY_V && action == GLFW_RELEASE)
        {
            if (g_pMeshesToDraw[g_selectedObjectIndex]->bIsVisible)
                g_pMeshesToDraw[g_selectedObjectIndex]->bIsVisible = false;

            else
                g_pMeshesToDraw[g_selectedObjectIndex]->bIsVisible = true;
        }

    }

    if (!areAnyModifiersDown(mods))
    {
        if (key == GLFW_KEY_W)
        {
            g_CameraPos += cameraSpeed * g_CameraFront;
        }

        if (key == GLFW_KEY_S)
        {
            g_CameraPos -= cameraSpeed * g_CameraFront;
        }

        if (key == GLFW_KEY_D)
        {
            g_CameraPos += glm::normalize(glm::cross(g_CameraFront, g_CameraUp)) * cameraSpeed;
        }

        if (key == GLFW_KEY_A)
        {
            g_CameraPos -= glm::normalize(glm::cross(g_CameraFront, g_CameraUp)) * cameraSpeed;
        }

        if (key == GLFW_KEY_SPACE)
        {
            g_CameraPos += cameraSpeed * g_CameraUp;
        }

        if (key == GLFW_KEY_X)
        {
            g_CameraPos -= cameraSpeed * g_CameraUp;
        }

        if (key == GLFW_KEY_1 && action == GLFW_PRESS) {
            ResetCameraTo(glm::vec3(0.0f, 370.0f, 0.0f), glm::vec3(0.0f), window);
        }

        if (key == GLFW_KEY_2 && action == GLFW_PRESS) {
			glm::vec3 target = plantCoords.front();
			target.y += 5.0f;
            glm::vec3 placement;

            for(glm::vec3& coord : freeCoords)
            {
                if(((coord.x == target.x + 10 || coord.x == target.x - 10) && coord.z == target.z) || ((coord.z == target.z + 10 || coord.z == target.z + 10) && coord.x == target.x))
					placement = coord;
			}
            placement.y += 5.0f;
            
            ResetCameraTo(placement, target, window);
        }

        if (key == GLFW_KEY_3 && action == GLFW_PRESS) {
            glm::vec3 target = crystalCoords.front();
            target.y += 2.0f;
            glm::vec3 placement;

            for (glm::vec3& coord : freeCoords)
            {
                if (((coord.x == target.x + 10 || coord.x == target.x - 10) && coord.z == target.z) || ((coord.z == target.z + 10 || coord.z == target.z + 10) && coord.x == target.x))
                    placement = coord;
            }
            placement.y += 5.0f;

            ResetCameraTo(placement, target, window);
        }

        if (key == GLFW_KEY_4 && action == GLFW_PRESS) {
            glm::vec3 target = skellyCoords.front();
            target.y += 2.0f;
            glm::vec3 placement;

            for (glm::vec3& coord : freeCoords)
            {
                if (((coord.x == target.x + 10 || coord.x == target.x - 10) && coord.z == target.z) || ((coord.z == target.z + 10 || coord.z == target.z + 10) && coord.x == target.x))
                    placement = coord;
            }
            placement.y += 5.0f;

            ResetCameraTo(placement, target, window);
        }

        if (key == GLFW_KEY_5 && action == GLFW_PRESS) {
            for (int i = 0; i < g_pMeshesToDraw.size(); i++)
            {
                if (g_pMeshesToDraw[i]->meshFileName == "assets/models/Floors/SM_Env_Dwarf_Roof_03.ply" ||
                    g_pMeshesToDraw[i]->meshFileName == "assets/models/Floors/SM_Env_Dwarf_Roof_02.ply" ||
                    g_pMeshesToDraw[i]->meshFileName == "assets/models/Floors/SM_Env_Dwarf_Roof_01.ply")
                {
                    if (g_pMeshesToDraw[i]->bIsVisible == true)
                        g_pMeshesToDraw[i]->bIsVisible = false;

                    else
                        g_pMeshesToDraw[i]->bIsVisible = true;
                    
                }
            }
        }

        if (key == GLFW_KEY_6 && action == GLFW_PRESS) {
            if (!sun) {
                ::g_pLights->theLights[29].param2.x = 1.0f;
                ::g_pLights->theLights[29].param1.x = 2.0f;
                ::g_pLights->theLights[29].param1.x = 0.0f;
                ::g_pLights->theLights[29].param1.x = 0.0f;
                ::g_pLights->theLights[29].position = glm::vec4(0.0f, 300.0f, 0.0f, 1.0f);
                ::g_pLights->theLights[29].diffuse = glm::vec4(1.0f, 0.9f, 0.6f, 1.0f);
                ::g_pLights->theLights[29].specular = glm::vec4(0.9f, 0.85f, 0.6f, 1.0f);
				::g_pLights->theLights[29].atten = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f); 

				::g_pLights->theLights[8].param2.x = 0.0f;
                ::g_pLights->theLights[9].param2.x = 0.0f;
                ::g_pLights->theLights[10].param2.x = 0.0f;

				sun = true;
            }
            else {
                ::g_pLights->theLights[8].param2.x = 1.0f;
                ::g_pLights->theLights[9].param2.x = 1.0f;
                ::g_pLights->theLights[10].param2.x = 1.0f;

				sun = false;
            }
		}
    }
}

void UpdateYawPitchFromFront(const glm::vec3& front)
{
    yaw = glm::degrees(atan2(front.z, front.x));
    pitch = glm::degrees(asin(front.y));
}