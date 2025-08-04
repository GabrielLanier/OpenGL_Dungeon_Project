//#include <glad/glad.h>
//#include <GLFW/glfw3.h>
#include "GlobalOpenGL.h"
//#include "linmath.h"
#include <glm/glm.hpp>
#include <glm/vec3.hpp> // glm::vec3
#include <glm/vec4.hpp> // glm::vec4
#include <glm/mat4x4.hpp> // glm::mat4
#include <glm/gtc/matrix_transform.hpp> 
// glm::translate, glm::rotate, glm::scale, glm::perspective
#include <glm/gtc/type_ptr.hpp> // glm::value_ptr

#include <stdlib.h>
#include <stdio.h>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>
#include <filesystem>

#include "cShaderManager/cShaderManager.h"
#include "cVAOManager/cVAOManager.h"
#include "cLightManager.h"
#include "cMeshObject.h"
#include "cLightHelper/cLightHelper.h"
#include "CreationFunctions.hpp"
#include "mouse_callback.hpp"
#include "camera.hpp"



//time variables 
float lastFrameTime = 0.0f;
float currentFrameTime;
float deltatime;

std::ifstream dungeonFile("dungeon_map.txt");

std::vector<std::string> dungeonMaping;

std::string dungeonRow;


cShaderManager* g_pTheShaderManager = NULL;
cVAOManager* g_pMeshManager = NULL;
cLightManager* g_pLights = NULL;

cMeshObject* g_pSmoothSphere = NULL;
cMeshObject* g_pSecondLight = NULL;

extern unsigned int g_selectedLightIndex;

unsigned int g_NumVerticiesToDraw = 0;
unsigned int g_SizeOfVertexArrayInBytes = 0;

namespace fs = std::filesystem;

void LoadFilesIntoVAOManager(GLuint program);

std::vector<cMeshObject*> g_pMeshesToDraw;
void LoadModelsIntoScene();
void flickerLights();
void boxMap();

void DrawMesh(cMeshObject* pCurrentMesh, GLint program);

static void error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);


int main(void)
{
    GLFWwindow* window;


    GLuint program;
    GLint mvp_location;

    namespace fs = std::filesystem; // or std::experimental::filesystem if needed

    fs::directory_iterator it("assets/models/Plants/unused");
    fs::directory_iterator end;

    for (; it != end; ++it)
    {
        if (fs::is_regular_file(*it)) {
            std::cout << "File: " << it->path().filename() << "\n";
        }
    }


    if (!dungeonFile.is_open())
    {
        std::cout << "Failed to open dungeon map file" << std::endl;
    }

    else
    {
        boxMap();
        for (std::string line : dungeonMaping)
        {
			std::cout << line << std::endl;
        }
    }

    glfwSetErrorCallback(error_callback);
    if (!glfwInit())
    {
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    window = glfwCreateWindow(640, 480, "Simple example", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwMakeContextCurrent(window);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glfwSwapInterval(1);

    

    ::g_pTheShaderManager = new cShaderManager();

    ::g_pTheShaderManager->setBasePath("assets/shaders/");

    cShaderManager::cShader vert_shader;
    vert_shader.fileName = "vertex_shader.glsl";

    cShaderManager::cShader frag_shader;
    frag_shader.fileName = "fragment_shader.glsl";


    if (::g_pTheShaderManager->createProgramFromFile("shader1", vert_shader, frag_shader))
    {
        std::cout << "Shaders succesfully created!" << std::endl;
    }
    else
    {
        std::cout << ::g_pTheShaderManager->getLastError() << std::endl;
    }

    program = ::g_pTheShaderManager->getIDFromFriendlyName("shader1");

    mvp_location = glGetUniformLocation(program, "MVP");

    ::g_pLights = new cLightManager();
    ::g_pLights->GetUniformLocations(program);

    LoadFilesIntoVAOManager(program);

    LoadModelsIntoScene();

    glEnable(GL_DEPTH_TEST);
    glCullFace(GL_BACK);


    while (!glfwWindowShouldClose(window))
    {
        currentFrameTime = glfwGetTime();
        deltatime = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;

        float ratio;
        int width, height;
        //       mat4x4 m, p, mvp;
        glm::mat4 matProj, matView;
        glfwGetFramebufferSize(window, &width, &height);
        ratio = width / (float)height;
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(program);

        GLint proj_location = glGetUniformLocation(program, "mProj");
        GLint view_location = glGetUniformLocation(program, "mView");


        //mat4x4_ortho(p, -ratio, ratio, -1.f, 1.f, 1.f, -1.f);
        matProj = glm::perspective(0.6f,
            ratio,
            0.1f,
            1000.0f);

        matView = glm::mat4(1.0f);

        glm::vec3 upVector = glm::vec3(0.0f, 1.0f, 0.0f);

        matView = glm::lookAt(g_CameraPos,
            g_CameraPos +g_CameraFront,
            upVector);

        GLint eyeLocation_UL = glGetUniformLocation(program, "eyeLocation");

        glUniform3f(eyeLocation_UL,
            ::g_CameraPos.x, ::g_CameraPos.y, ::g_CameraPos.z);

        glUniformMatrix4fv(proj_location, 1, GL_FALSE, glm::value_ptr(matProj));
        glUniformMatrix4fv(view_location, 1, GL_FALSE, glm::value_ptr(matView));

        ::g_pLights->UpdateShaderUniforms(program);
        flickerLights();

        for (unsigned int index = 0; index != ::g_pMeshesToDraw.size(); index++)
        {
            cMeshObject* pCurrentMesh = ::g_pMeshesToDraw[index];
            DrawMesh(pCurrentMesh, program);
        }


        

        std::stringstream ssWindowTitle;

        ssWindowTitle << "Camera (XYZ)" << ::g_CameraPos.x << ","
            << ::g_CameraPos.y << ", " << ::g_CameraPos.z << std::endl;

        glfwSetWindowTitle(window, ssWindowTitle.str().c_str());

       

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    exit(EXIT_SUCCESS);
}

void LoadFilesIntoVAOManager(GLuint program)
{
    ::g_pMeshManager = new cVAOManager();

    std::string modelPath;

    std::string folderPath;

    for (int i = 1; i <= 3; i++)
    {
        modelPath = "assets/models/Floors/SM_Env_Dwarf_Floor_0" + std::to_string(i) + ".ply";

        sModelDrawInfo floorInfo;
        if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, floorInfo, program, true, true))
        {
            std::cout << "Floor " << i << " NOT loaded into VAO!" << std::endl;
        }
    }

    for (int i = 1; i <= 3; i++)
    {
        modelPath = "assets/models/Floors/SM_Env_Dwarf_Roof_0" + std::to_string(i) + ".ply";

        sModelDrawInfo floorInfo;
        if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, floorInfo, program, true, true))
        {
            std::cout << "Roof " << i << " NOT loaded into VAO!" << std::endl;
        }
    }

    for (int i = 1; i <= 6; i++)
    {
        modelPath = "assets/models/Walls/SM_Env_Dwarf_Wall_0" + std::to_string(i) + ".ply";

        sModelDrawInfo wallInfo;
        if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, wallInfo, program, true, true))
        {
            std::cout << "Wall " << i << " NOT loaded into VAO!" << std::endl;
        }
    }

    for (int i = 1; i <= 5; i++)
    {
        modelPath = "assets/models/Crystals/SM_Env_Crystals_Cluster_Large_0" + std::to_string(i) + ".ply";

        sModelDrawInfo crystalInfo;
        if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, crystalInfo, program, true, true))
        {
            std::cout << "Crystal " << i << " NOT loaded into VAO!" << std::endl;
        }
    }


    modelPath = "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_03.ply";
    sModelDrawInfo archInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, archInfo, program, true, true))
    {
        std::cout << "Arch 3 NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Walls/SM_Env_Dwarf_Wall_Broken_05.ply";
    sModelDrawInfo brokeWall;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, brokeWall, program, true, true))
    {
        std::cout << "Broken wall NOT loaded into VAO!" << std::endl;
    }

    //extras
    modelPath = "assets/models/Floors/SM_Env_Floor_Grate_01.ply";
    sModelDrawInfo grateInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, archInfo, program, true, true))
    {
        std::cout << "Floor grate NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Props and Decorations/SM_Env_Camp_Well_01.ply";
    sModelDrawInfo wellInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, wellInfo, program, true, true))
    {
        std::cout << "Well NOT loaded into VAO!" << std::endl;
    }

    //plants
    modelPath = "assets/models/Plants/SM_Env_Grass_Thin_01.ply";
    sModelDrawInfo grassThinInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, grassThinInfo, program, true, true))
    {
        std::cout << "Grass Thin NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Plants/SM_Env_GrassPatch_01.ply";
    sModelDrawInfo grassPatchInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, grassPatchInfo, program, true, true))
    {
        std::cout << "Grass Patch NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Plants/SM_Env_Tree_Large_02.ply";
    sModelDrawInfo treeLargeInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, treeLargeInfo, program, true, true))
    {
        std::cout << "Tree Large NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Plants/SM_Env_Tree_Vines_05.ply";
    sModelDrawInfo treeVines05Info;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, treeVines05Info, program, true, true))
    {
        std::cout << "Tree Vines 05 NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Plants/SM_Env_Flowers_02.ply";
    sModelDrawInfo flowersInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, treeVines05Info, program, true, true))
    {
        std::cout << "Flowers NOT loaded into VAO!" << std::endl;
    }

    //torches
    modelPath = "assets/models/Torches/kerzenflamme2_v3.ply";
    sModelDrawInfo kerzenFlameInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, kerzenFlameInfo, program, true, true))
    {
        std::cout << "Candle Flame NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Torches/SM_Prop_Dwarf_Torch_02.ply";
    sModelDrawInfo dwarfTorchInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, dwarfTorchInfo, program, true, true))
    {
        std::cout << "Torch NOT loaded into VAO!" << std::endl;
    }

    //props
    modelPath = "assets/models/Props and Decorations/SM_Prop_Barrel_01.ply";
    sModelDrawInfo barrelInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, barrelInfo, program, true, true))
    {
        std::cout << "Barrel NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Props and Decorations/SM_Item_Bag_02.ply";
    sModelDrawInfo bagInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, bagInfo, program, true, true))
    {
        std::cout << "Bag NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Props and Decorations/SM_Item_Bottle_01.ply";
    sModelDrawInfo bottle01Info;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, bottle01Info, program, true, true))
    {
        std::cout << "Bottle_01 NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Props and Decorations/SM_Item_Bottle_Candle_01.ply";
    sModelDrawInfo bottleCandleInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, bottleCandleInfo, program, true, true))
    {
        std::cout << "Bottle_Candle NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Props and Decorations/SM_Item_Candelabra_02.ply";
    sModelDrawInfo candelabraInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, candelabraInfo, program, true, true))
    {
        std::cout << "Candelabra NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Props and Decorations/SM_Item_Candle_01.ply";
    sModelDrawInfo candleInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, candleInfo, program, true, true))
    {
        std::cout << "Candle NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Props and Decorations/SM_Item_Chalice_01.ply";
    sModelDrawInfo chaliceInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, chaliceInfo, program, true, true))
    {
        std::cout << "Chalice NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Props and Decorations/SM_Prop_Lantern_01.ply";
    sModelDrawInfo lanternInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, lanternInfo, program, true, true))
    {
        std::cout << "Lantern NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Dead bodies, etc/SM_Prop_DeadBody_Dwarf_03.ply";
    sModelDrawInfo deadBody03Info;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, deadBody03Info, program, true, true))
    {
        std::cout << "DeadBody Dwarf 03 NOT loaded into VAO!" << std::endl;
    }

    modelPath = "assets/models/Dead bodies, etc/SM_Prop_DeadBody_Dwarf_04.ply";
    sModelDrawInfo deadBody04Info;
    if (!::g_pMeshManager->LoadModelIntoVAO(modelPath, deadBody04Info, program, true, true))
    {
        std::cout << "DeadBody Dwarf 04 NOT loaded into VAO!" << std::endl;
    }

    std::string skeletonCagePath = "assets/models/Dead bodies, etc/SM_Prop_Skeleton_Cage_01.ply";
    sModelDrawInfo skeletonCageInfo;
    if (!::g_pMeshManager->LoadModelIntoVAO(skeletonCagePath, skeletonCageInfo, program, true, true))
    {
        std::cout << "Skeleton Cage NOT loaded into VAO!" << std::endl;
    }
}

void LoadModelsIntoScene()
{
    /*cMeshObject* grassPatch = new cMeshObject();
    grassPatch->meshFileName = "assets/models/Props and Decorations/SM_Prop_Barrel_01.ply";
    grassPatch->bOverrideVertexModelColour = true;
    grassPatch->colourRGB = glm::vec3(0.0f, 1.0f, 0.0f);
    grassPatch->position.x = 0;
    grassPatch->position.z = 0;
    grassPatch->position.y = 10;
    grassPatch->scale = 10.0;
    grassPatch->orientation.x = 0.0;
    g_pMeshesToDraw.push_back(grassPatch);*/


    dungeonFrameBuilder(0.0f, 0.0f ,0.0f, 10.0, 10.0, 1.0f, dungeonMaping, ::g_pMeshesToDraw);

    

    /*cMeshObject* pWarehouse = new cMeshObject();
    pWarehouse->meshFileName = "assets/models/Warehouse_xyz_n_rgba.ply";
    pWarehouse->position.y = -20.0f;
    pWarehouse->orientation.y = 90.0f;

    ::g_pMeshesToDraw.push_back(pWarehouse);*/
}

void DrawMesh(cMeshObject* pCurrentMesh, GLint program)
{
    if (!pCurrentMesh->bIsVisible)
    {
        return;
    }

    glm::mat4 matModel;
    GLint Model_location = glGetUniformLocation(program, "mModel");
    GLint useOverrideColor_location = glGetUniformLocation(program, "bUseOverrideColor");
    GLint overrideColor_location = glGetUniformLocation(program, "colorOverride");

    if (pCurrentMesh->bOverrideVertexModelColour)
    {
        glUniform3f(overrideColor_location, pCurrentMesh->colourRGB.r,
            pCurrentMesh->colourRGB.g, pCurrentMesh->colourRGB.b);

        glUniform1f(useOverrideColor_location, GL_TRUE); // 1.0f

    }
    else
    {
        glUniform1f(useOverrideColor_location, GL_FALSE);
    }



    //         mat4x4_identity(m);
    matModel = glm::mat4(1.0f);

    glm::mat4 translation = glm::translate(glm::mat4(1.0f), pCurrentMesh->position);

    //mat4x4_rotate_Z(m, m, (float) glfwGetTime());
    glm::mat4 rotateX = glm::rotate(glm::mat4(1.0f),
        pCurrentMesh->orientation.x,
        glm::vec3(1.0f, 0.0f, 0.0f));

    glm::mat4 rotateY = glm::rotate(glm::mat4(1.0f),
        pCurrentMesh->orientation.y,
        glm::vec3(0.0f, 1.0f, 0.0f));

    glm::mat4 rotateZ = glm::rotate(glm::mat4(1.0f),
        pCurrentMesh->orientation.z,
        glm::vec3(0.0f, 0.0f, 1.0f));

    float uniformScale = pCurrentMesh->scale;
    glm::mat4 scaleXYZ = glm::scale(glm::mat4(1.0f),
        glm::vec3(uniformScale, uniformScale, uniformScale));

    matModel = matModel * translation * rotateX * rotateY * rotateZ * scaleXYZ;



    //m = m * rotateZ;

    //mat4x4_mul(mvp, p, m);
    //mvp = matProj * matView * matModel;

    if (pCurrentMesh->bIsWireframe)
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }


    //glUniformMatrix4fv(mvp_location, 1, GL_FALSE, (const GLfloat*) mvp);
    glUniformMatrix4fv(Model_location, 1, GL_FALSE, glm::value_ptr(matModel));

    GLint mModelIt_location = glGetUniformLocation(program, "mModel_InverseTranpose");

    // gets rid of any translation (movement) and scaling. leaves only roation
    glm::mat4 matModelIt = glm::inverse(glm::transpose(matModel));
    glUniformMatrix4fv(mModelIt_location, 1, GL_FALSE, glm::value_ptr(matModelIt));

    //glDrawArrays(GL_TRIANGLES, 0, g_NumVerticiesToDraw);
    sModelDrawInfo modelToDraw;

    if (::g_pMeshManager->FindDrawInfoByModelName(pCurrentMesh->meshFileName,
        modelToDraw))
    {
        glBindVertexArray(modelToDraw.VAO_ID);
        glDrawElements(GL_TRIANGLES, modelToDraw.numberOfIndices,
            GL_UNSIGNED_INT, (void*)0);
        glBindVertexArray(0);
    }
}


void flickerLights()
{
    float time = glfwGetTime();
    float flicker = 1.0 + 0.5f * sin(time * 10.0f); 
    float baseAttenY = 0.05f;

    ::g_pLights->theLights[0].atten.y = baseAttenY * flicker;
    ::g_pLights->theLights[1].atten.y = baseAttenY * flicker;
    ::g_pLights->theLights[2].atten.y = baseAttenY * flicker;
    ::g_pLights->theLights[3].atten.y = baseAttenY * flicker;
    ::g_pLights->theLights[4].atten.y = baseAttenY * flicker;
    ::g_pLights->theLights[5].atten.y = baseAttenY * flicker;
    ::g_pLights->theLights[6].atten.y = baseAttenY * flicker;
    ::g_pLights->theLights[7].atten.y = baseAttenY * flicker;

    if(sun)
    {
        flicker = 1.0 +  sin(time * 0.1f);
        ::g_pLights->theLights[29].atten.y = baseAttenY * flicker;
        ::g_pLights->theLights[29].diffuse = glm::vec4(1.0f * flicker, 0.9f * flicker, 0.6f * flicker, 1.0f);
        ::g_pLights->theLights[29].specular = glm::vec4(0.9f * flicker, 0.85f * flicker, 0.6f * flicker, 1.0f);
	}
}

void boxMap() {
    
    //dungeonMaping.push
    std::vector<std::string> tempMap;

    while (std::getline(dungeonFile, dungeonRow))
        tempMap.push_back(dungeonRow);
   
	int longestRow = 0;
    for(const std::string row : tempMap) {
        if(row.length() > longestRow) {
            longestRow = row.length();
		}
	}

	dungeonMaping.push_back(std::string(longestRow + 2, '\\')); 
    for (int i = 0; i < tempMap.size(); i++) {
        int lengthDiff = longestRow - tempMap[i].length();
		dungeonMaping.push_back("\\" + tempMap[i] + std::string(lengthDiff, ' ') + "\\");
    }
	dungeonMaping.push_back(std::string(longestRow + 2, '\\'));
}