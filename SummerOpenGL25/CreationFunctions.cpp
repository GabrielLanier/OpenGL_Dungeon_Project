#include "CreationFunctions.hpp"

std::list<glm::vec3> freeCoords;

std::vector<glm::vec3> plantCoords;

std::vector<glm::vec3> skellyCoords;

std::vector<glm::vec3> crystalCoords;

int currentPropLightIndex = 16;

int numOfCeilingHoles = 0;

int numOfTorches = 0;
int maxTorches = 8;

int numOfCrystals = 0;
int maxCrystals = 5;

int numOfBottles = 0;
int maxBottles = 5;

int numOfCandles = 0;
int maxCandles = 1;

int numOfDeadBodies = 0;
int maxDeadBodies = 3;

int numOfCandelabras = 0;
int maxCandelabras = 1;

int numOfLanterns = 0;
int maxLanterns = 1;

int numOfBags = 0;
int maxBags = 1;

int numOfBarrels = 0;
int maxBarrels = 3;

int numOfSkeletonCages = 0;
int maxSkeletonCages = 1;

int numOfCups = 0;
int maxCups = 3;

int numOfBottleCandles = 0;
int maxBottleCandles = 1;

bool allPropsPlaced = false;
int it = 0;
int currentTotalProps = 0;
int totalProps = maxBottles + maxCandles + maxDeadBodies + maxCandelabras +
maxLanterns + maxBags + 3  + maxSkeletonCages +
maxCups + maxBottleCandles;  


void dungeonFrameBuilder(float centerX, float centerZ, float yLevel, float objLength, float objWidth, float objHeight, std::vector<std::string> map, std::vector<cMeshObject*>& storage)
{
	int length = map.size();

	int numSinceHole{};

	bool wellPlaced = false;

	std::random_device rd;

	std::mt19937 gen(rd());

	std::uniform_int_distribution<> distribFoW(1, 300);
	std::uniform_int_distribution<> distribChance(1, 100);

	for (int i = 1; i < length-1; i++)
	{
		int width = map[i].length();

		for (int j = 1; j < width-1; j++)
		{
			//make these '\' is null and surround map with these if there is an extension
			if(map[i][j] == ' ')
			{
				continue;
			}
			else
			{
				char up = (i > 1) && map[i][j] ? map[i - 1][j] : ' ';
				char down = (i < length - 2) ? map[i + 1][j] : ' ';
				char left = (j > 1) ? map[i][j - 1] : ' ';
				char right = (j < width - 2) ? map[i][j + 1] : ' ';

				bool treeTile = false;
				bool outerWallHasWalls = false;

				int isOuterWall{};
				int isDeadEnd{};

				float offsetX = centerX - ((objLength * length) / 2.0f) + objLength / 2.0f;
				float offsetZ = centerZ + ((objWidth * width) / 2.0f) - objWidth / 2.0f;

				if (up == ' ' || down == ' ') { isOuterWall += 1; }
				if (left == ' ' || right == ' ') { isOuterWall += 1; }

				//make into 4 checks for each direction
				//then make a check for perpendicular outer walls with a bool as the final variable output

				if (up == 'X') { isDeadEnd += 1; }
				if (down == 'X') { isDeadEnd += 1; }
				if (left == 'X') { isDeadEnd += 1; }
				if (right == 'X') { isDeadEnd += 1; }


				cMeshObject* floor = new cMeshObject();
				floor->meshFileName = isOuterWall > 0 ? "assets/models/Floors/SM_Env_Dwarf_Floor_03.ply" : map[i][j] == 'X' ? "assets/models/Floors/SM_Env_Dwarf_Floor_01.ply" : "assets/models/Floors/SM_Env_Dwarf_Floor_02.ply";
				floor->bOverrideVertexModelColour = true;
				floor->colourRGB = glm::vec3(0.4f, 0.4f, 0.4f);
				floor->position.x = offsetX + (i * objLength);
				floor->position.z = offsetZ - (j * objWidth);
				floor->position.y = yLevel;
				storage.push_back(floor);



				std::string wallModelName = map[i][j] == 'X' ?
					isOuterWall > 0 ? j < width / 3.0 ? "assets/models/Walls/SM_Env_Dwarf_Wall_01.ply" : j < width / 3 * 2.0 ? "assets/models/Walls/SM_Env_Dwarf_Wall_02.ply" : "assets/models/Walls/SM_Env_Dwarf_Wall_03.ply" :
					distribChance(gen) > 98 ? "assets/models/Walls/SM_Env_Dwarf_Wall_Broken_05.ply" : distribChance(gen) > 45 ? "assets/models/Walls/SM_Env_Dwarf_Wall_04.ply" : "assets/models/Walls/SM_Env_Dwarf_Wall_05.ply"
					: "assets/models/Walls/SM_Env_Dwarf_Wall_Archway_03.ply";
				std::string roofModelName = isOuterWall > 0 ? "assets/models/Floors/SM_Env_Dwarf_Roof_03.ply" : map[i][j] == 'X' ? "assets/models/Floors/SM_Env_Dwarf_Roof_01.ply" : "assets/models/Floors/SM_Env_Dwarf_Roof_02.ply";

				if (isOuterWall > 0) {

					if ((up == ' ' || down == ' ') && (up == 'X' || down == 'X') && isOuterWall != 2)
					{
						createWall(wallModelName, floor->position.x, yLevel + objWidth / 2.0, floor->position.z + objWidth / 2.0, 3.14, storage);
						createWall(wallModelName, floor->position.x, yLevel + objWidth / 2.0, floor->position.z - objWidth / 2.0, 0.0, storage);
						createRoof(roofModelName, objLength, objWidth, objHeight, floor, storage);
						outerWallHasWalls = true;
						numSinceHole++;
					}

					else if ((left == ' ' || right == ' ') && (left == 'X' || right == 'X') && isOuterWall != 2)
					{
						createWall(wallModelName, floor->position.x - objLength / 2.0, yLevel + objWidth / 2.0, floor->position.z, 1.57, storage);
						createWall(wallModelName, floor->position.x + objLength / 2.0, yLevel + objWidth / 2.0, floor->position.z, 4.71, storage);
						createRoof(roofModelName, objLength, objWidth, objHeight, floor, storage);
						outerWallHasWalls = true;
						numSinceHole++;
					}

					else
					{
						glm::vec3 point = glm::vec3(floor->position.x, floor->position.y, floor->position.z);
						if ((distribFoW(gen) > 290 || numSinceHole == 100) && numOfCeilingHoles < 3 && map[i][j] == 'X')
						{
							//createRoof("assets/models/Floors/SM_Env_Floor_Grate_01.ply", objLength, objWidth, objHeight, floor, storage);
							createPlantCluster(objLength, objWidth, objHeight, floor, storage);
							plantCoords.push_back(point);
							numOfCeilingHoles++;
							numSinceHole = 0;
						}

						else
						{
							createRoof(roofModelName, objLength, objWidth, objHeight, floor, storage);
							freeCoords.push_back(point);
							numSinceHole++;
						}
					}
					if (up == ' ')
					{
						createWall(wallModelName, floor->position.x - objLength / 2.0 + 0.6, yLevel + objWidth / 2.0, floor->position.z, 4.71, storage);
						if (distribFoW(rd) < 10 && !outerWallHasWalls && map[i][j] == 'X' && numOfTorches != 8)
						{
							createOuterTorch(floor, "up", storage);
							numOfTorches++;
						}
					}
					if (down == ' ')
					{
						createWall(wallModelName, floor->position.x + objLength / 2.0 - 0.6, yLevel + objWidth / 2.0, floor->position.z, 1.57, storage);
						if (distribFoW(rd) < 10 && !outerWallHasWalls && map[i][j] == 'X' && numOfTorches != 8)
						{
							createOuterTorch(floor, "down", storage);
							numOfTorches++;
						}
					}
					if (left == ' ')
					{
						createWall(wallModelName, floor->position.x, yLevel + objWidth / 2.0, floor->position.z + objWidth / 2.0 - 0.6, 0.0, storage);
						if (distribFoW(rd) < 10 && !outerWallHasWalls && map[i][j] == 'X' && numOfTorches != 8)
						{
							createOuterTorch(floor, "left", storage);
							numOfTorches++;
						}
					}
					if (right == ' ')
					{
						createWall(wallModelName, floor->position.x, yLevel + objWidth / 2.0, floor->position.z - objWidth / 2.0 + 0.6, 3.14, storage);
						if (distribFoW(rd) < 10 && !outerWallHasWalls && map[i][j] == 'X' && numOfTorches != 8)
						{
							createOuterTorch(floor, "right", storage);
							numOfTorches++;
						}
					}


				}

				else if (isOuterWall == 0 && map[i][j] == 'X')
				{
					if (up == '.')
					{
						createWall(wallModelName, floor->position.x - objLength / 2.0, yLevel + objWidth / 2.0, floor->position.z, 1.57, storage);
						if (distribFoW(rd) < 10 && !outerWallHasWalls && map[i][j] == 'X' && numOfTorches != 8 && wallModelName != "assets/models/Walls/SM_Env_Dwarf_Wall_Broken_05.ply")
						{
							createInnerTorch(floor, "up", storage);
							numOfTorches++;
						}
					}

					if (down == '.')
					{
						createWall(wallModelName, floor->position.x + objLength / 2.0, yLevel + objWidth / 2.0, floor->position.z, 4.71, storage);
						if (distribFoW(rd) < 10 && !outerWallHasWalls && map[i][j] == 'X' && numOfTorches != 8 && wallModelName != "assets/models/Walls/SM_Env_Dwarf_Wall_Broken_05.ply")
						{
							createInnerTorch(floor, "down", storage);
							numOfTorches++;
						}
					}

					if (left == '.')
					{
						createWall(wallModelName, floor->position.x, yLevel + objWidth / 2.0, floor->position.z + objWidth / 2.0, 3.14, storage);
						if (distribFoW(rd) < 10 && !outerWallHasWalls && map[i][j] == 'X' && numOfTorches != 8 && wallModelName != "assets/models/Walls/SM_Env_Dwarf_Wall_Broken_05.ply")
						{
							createInnerTorch(floor, "left", storage);
							numOfTorches++;
						}
					}

					if (right == '.')
					{
						createWall(wallModelName, floor->position.x, yLevel + objWidth / 2.0, floor->position.z - objWidth / 2.0, 0.0, storage);
						if (distribFoW(rd) < 10 && !outerWallHasWalls && map[i][j] == 'X' && numOfTorches != 8 && wallModelName != "assets/models/Walls/SM_Env_Dwarf_Wall_Broken_05.ply")
						{
							createInnerTorch(floor, "right", storage);
							numOfTorches++;
						}
					}

					createRoof(roofModelName, objLength, objWidth, objHeight, floor, storage);
					numSinceHole++;
				}

				else {
					glm::vec3 point = glm::vec3(floor->position.x, floor->position.y, floor->position.z);
					if (isDeadEnd == 3 && distribChance(rd) < 25 && !wellPlaced) {
						cMeshObject* well = new cMeshObject();
						well->meshFileName = "assets/models/Props and Decorations/SM_Env_Camp_Well_01.ply";
						well->bOverrideVertexModelColour = true;
						well->colourRGB = glm::vec3(0.396f, 0.263f, 0.129f);
						well->position.x = floor->position.x;
						well->position.z = floor->position.z;
						well->position.y = floor->position.y + objHeight + 1.0;
						storage.push_back(well);

						wellPlaced = true;

						createRoof(roofModelName, objLength, objWidth, objHeight, floor, storage);

					}
					//tree placement
					else if (((distribFoW(gen) > 290) || numSinceHole == 100) && numOfCeilingHoles < 3)
					{
						//createRoof("assets/models/Floors/SM_Env_Floor_Grate_01.ply", objLength, objWidth, objHeight, floor, storage);
						createPlantCluster(objLength, objWidth, objHeight, floor, storage);
						plantCoords.push_back(point);
						numOfCeilingHoles++;
						numSinceHole = 0;
					}
					else
					{
						freeCoords.push_back(point);
						createRoof(roofModelName, objLength, objWidth, objHeight, floor, storage);
						numSinceHole++;
					}
				}
			}

		}
	}
	propPlacer(storage);
}

void createRoof(std::string modelName, float objLength, float objWidth, float objHeight, cMeshObject* floor, std::vector<cMeshObject*>& storage) {
	cMeshObject* roof = new cMeshObject();
	roof->meshFileName = modelName;
	roof->bOverrideVertexModelColour = true;
	roof->colourRGB = modelName == "assets/models/Floors/SM_Env_Floor_Grate_01.ply" ? glm::vec3(0.396f, 0.263f, 0.129f) : glm::vec3(0.4f);
	roof->position.x = floor->position.x;
	roof->position.z = floor->position.z;
	roof->position.y = floor->position.y + objWidth + objHeight / 1.8;
	roof->orientation.x = 3.14;
	storage.push_back(roof);
}

void createWall(std::string modelName, float x, float y, float z, float orientationY, std::vector<cMeshObject*>& storage) {
	cMeshObject* wall = new cMeshObject();

	wall->meshFileName = modelName;
	wall->bOverrideVertexModelColour = true;
	wall->colourRGB = glm::vec3(0.9f, 0.9f, 0.9f);
	wall->position.x = x;
	wall->position.y = y;
	wall->position.z = z;
	wall->orientation.y = orientationY;

	storage.push_back(wall);
}

//create a tree, pine or flower, and add bushes or grass around it
void createPlantCluster(float objLength, float objWidth, float objHeight, cMeshObject* floor,std::vector<cMeshObject*>& storage) {
	cMeshObject* grass = new cMeshObject();
	grass->meshFileName = "assets/models/Plants/SM_Env_GrassPatch_01.ply";
	grass->bOverrideVertexModelColour = true;
	grass->colourRGB = glm::vec3(0.0f, 1.0f, 0.0f);
	grass->position.x = floor->position.x;
	grass->position.z = floor->position.z;
	grass->position.y = floor->position.y + 0.8;
	grass->scale = 4.5f;
	storage.push_back(grass);

	cMeshObject* tree = new cMeshObject();
	tree->meshFileName = "assets/models/Plants/SM_Env_Tree_Large_02.ply";
	tree->bOverrideVertexModelColour = true;
	tree->colourRGB = glm::vec3(0.0f, 1.0f, 0.0f);
	tree->position.x = floor->position.x;
	tree->position.z = floor->position.z;
	tree->position.y = 5.0;
	tree->scale = 0.5f;
	storage.push_back(tree);

	::g_pLights->theLights[8 + numOfCeilingHoles].param2.x = 1.0f; // turn on
	::g_pLights->theLights[8 + numOfCeilingHoles].param1.x = 2.0f; // light type = point light
	::g_pLights->theLights[8 + numOfCeilingHoles].param1.x = 5.0f; //inner angle
	::g_pLights->theLights[8 + numOfCeilingHoles].param1.x = 15.0f; //outer angle
	::g_pLights->theLights[8 + numOfCeilingHoles].position = glm::vec4(floor->position.x, 20.0f, floor->position.z, 1.0f);
	::g_pLights->theLights[8 + numOfCeilingHoles].diffuse = glm::vec4(1.0f, 0.9f, 0.6f, 1.0f);
	::g_pLights->theLights[8 + numOfCeilingHoles].specular = glm::vec4(0.9f, 0.85f, 0.6f, 1.0f);
	::g_pLights->theLights[8 + numOfCeilingHoles].atten.x = 0.0f; // constant
	::g_pLights->theLights[8 + numOfCeilingHoles].atten.y = 0.1f; // linear
	::g_pLights->theLights[8 + numOfCeilingHoles].atten.z = 0.02f; // quadratic
	::g_pLights->theLights[8 + numOfCeilingHoles].param1.w = glm::cos(glm::radians(5.5f));

	cMeshObject* flowers = new cMeshObject();
	flowers->meshFileName = "assets/models/Plants/SM_Env_Flowers_02.ply";
	flowers->bOverrideVertexModelColour = true;
	flowers->colourRGB = glm::vec3(0.8f, 0.3f, 0.5f);  // soft magenta
	flowers->position.x = floor->position.x;
	flowers->position.z = floor->position.z + 2.0;
	flowers->position.y = floor->position.y + 2.5;
	flowers->scale = 2.0f;
	storage.push_back(flowers);

	cMeshObject* treeVines05 = new cMeshObject();
	treeVines05->meshFileName = "assets/models/Plants/SM_Env_Tree_Vines_05.ply";
	treeVines05->bOverrideVertexModelColour = true;
	treeVines05->colourRGB = glm::vec3(0.3f, 0.6f, 0.3f);  // muted leafy green
	treeVines05->position.x = floor->position.x;
	treeVines05->position.z = floor->position.z - 2.0;
	treeVines05->position.y = floor->position.y + 0.6;
	treeVines05->scale = 1.0f;
	storage.push_back(treeVines05);

	for (int i = 1; i <= 4; i++)
	{
		cMeshObject* grassPatch = new cMeshObject();
		grassPatch->meshFileName = "assets/models/Plants/SM_Env_Grass_Thin_01.ply";
		grassPatch->bOverrideVertexModelColour = true;
		grassPatch->colourRGB = glm::vec3(0.2f, 0.5f, 0.2f);  // deep grass green
		grassPatch->position.x = i == 1 ? floor->position.x + 2 : i == 2 ? floor->position.x - 2 : floor->position.x;
		grassPatch->position.z = i == 3 ? floor->position.z + 2 : i == 4 ? floor->position.z - 2 : floor->position.z;
		grassPatch->position.y = floor->position.y + 1.7;
		grassPatch->scale = 1.0f;
		storage.push_back(grassPatch);
	}
}

void createOuterTorch(cMeshObject* floor, std::string direction, std::vector<cMeshObject*>& storage) {
	cMeshObject* torch = new cMeshObject();
	torch->meshFileName = "assets/models/Torches/SM_Prop_Dwarf_Torch_02.ply";
	torch->bOverrideVertexModelColour = true;
	torch->colourRGB = glm::vec3(0.0f, 0.0f, 0.0f);
	torch->position.x = direction == "up" ? floor->position.x - 3 : direction == "down" ? floor->position.x + 3 : floor->position.x;
	torch->position.z = direction == "left" ? floor->position.z + 3 : direction == "right" ? floor->position.z - 3 : floor->position.z;
	torch->position.y = floor->position.y + 5.5;
	torch->orientation.y = direction == "up" ? 4.71 : direction == "down" ? 1.57 : direction == "left" ? 0.0 : 3.14;
	torch->scale = 1.0f;
	storage.push_back(torch);

	cMeshObject* candle = new cMeshObject();
	candle->meshFileName = "assets/models/Torches/kerzenflamme2_v3.ply";
	candle->bOverrideVertexModelColour = true;
	candle->colourRGB = glm::vec3(1.0f, 0.5f, 0.0f);
	candle->position.x = torch->position.x + (direction == "up" ? -0.2f : direction == "down" ? 0.2f : 0.0f);
	candle->position.z = torch->position.z + (direction == "left" ? 0.2f : direction == "right" ? -0.2f : 0.0f);
	candle->position.y = torch->position.y + 0.25;  // Slightly above torch base
	candle->orientation.y = torch->orientation.y;
	candle->scale = 1.0f;
	storage.push_back(candle);

	::g_pLights->theLights[0 + numOfTorches].param2.x = 1.0f; // turn on
	::g_pLights->theLights[0 + numOfTorches].param1.x = 0.0f; // light type = point lighs
	::g_pLights->theLights[0 + numOfTorches].position = glm::vec4(torch->position.x, torch->position.y, torch->position.z, 1.0f);
	::g_pLights->theLights[0 + numOfTorches].diffuse = glm::vec4(0.6f, 0.3f, 0.1f, 1.0f);
	::g_pLights->theLights[0 + numOfTorches].specular = glm::vec4(0.5f, 0.27f, 0.0f, 1.0f);
	::g_pLights->theLights[0 + numOfTorches].atten.x = 0.0f; // constant
	::g_pLights->theLights[0 + numOfTorches].atten.y = 0.05f; // linear
	::g_pLights->theLights[0 + numOfTorches].atten.z = 0.1f; // quadratic
}

void createInnerTorch(cMeshObject* floor, std::string direction, std::vector<cMeshObject*>& storage) {
	cMeshObject* torch = new cMeshObject();
	torch->meshFileName = "assets/models/Torches/SM_Prop_Dwarf_Torch_02.ply";
	torch->bOverrideVertexModelColour = true;
	torch->colourRGB = glm::vec3(0.0f, 0.0f, 0.0f);
	torch->position.x = direction == "up" ? floor->position.x - 5.5 : direction == "down" ? floor->position.x + 5.5 : floor->position.x;
	torch->position.z = direction == "left" ? floor->position.z + 5.5 : direction == "right" ? floor->position.z - 5.5 : floor->position.z;
	torch->position.y = floor->position.y + 5.5;
	torch->orientation.y = direction == "up" ? 1.57 : direction == "down" ? 4.71 : direction == "left" ? 3.14 : 0.0;
	torch->scale = 1.0f;
	storage.push_back(torch);

	cMeshObject* candle = new cMeshObject();
	candle->meshFileName = "assets/models/Torches/kerzenflamme2_v3.ply";
	candle->bOverrideVertexModelColour = true;
	candle->colourRGB = glm::vec3(1.0f, 0.5f, 0.0f);
	candle->position.x = torch->position.x + (direction == "up" ? -0.2f : direction == "down" ? 0.2f : 0.0f);
	candle->position.z = torch->position.z + (direction == "left" ? 0.2f : direction == "right" ? -0.2f : 0.0f);
	candle->position.y = torch->position.y + 0.25;  // Slightly above torch base
	candle->orientation.y = torch->orientation.y;
	candle->scale = 1.0f;
	storage.push_back(candle);

	::g_pLights->theLights[0 + numOfTorches].param2.x = 1.0f; // turn on
	::g_pLights->theLights[0 + numOfTorches].param1.x = 0.0f; // light type = point lighs
	::g_pLights->theLights[0 + numOfTorches].position = glm::vec4(torch->position.x, torch->position.y, torch->position.z, 1.0f);
	::g_pLights->theLights[0 + numOfTorches].diffuse = glm::vec4(0.6f, 0.3f, 0.1f, 1.0f);
	::g_pLights->theLights[0 + numOfTorches].specular = glm::vec4(0.5f, 0.27f, 0.0f, 1.0f);
	::g_pLights->theLights[0 + numOfTorches].atten.x = 0.0f; // constant
	::g_pLights->theLights[0 + numOfTorches].atten.y = 0.05f; // linear
	::g_pLights->theLights[0 + numOfTorches].atten.z = 0.1f; // quadratic
}





//after dungeon is generated, call the propPlacer and use the free coordinates to place everything
//keep triggering the loop until the max number of props are placed
void propPlacer(std::vector<cMeshObject*>& storage)
{
	std::random_device rd;

	std::mt19937 gen(rd());

	std::uniform_int_distribution<> chance(1, 100);

	while (!allPropsPlaced)
	{
		std::uniform_int_distribution<> randIt(1, static_cast<int>(freeCoords.size()) - 1);
		int offset = randIt(gen);
		std::list<glm::vec3>::iterator iterator = freeCoords.begin();
		std::advance(iterator, offset); 

		int num = chance(rd);

		if (numOfCrystals < maxCrystals)
		{
			createCrystal(*iterator, true, storage);
			freeCoords.erase(iterator);
			numOfCrystals++;
			std::cout << "num crystals" << numOfCrystals << std::endl;
		}
		else if (numOfBarrels < maxBarrels){
			createBarrel(*iterator, storage);
			freeCoords.erase(iterator);
			numOfBarrels++;
			std::cout << "num barr" << numOfBarrels << std::endl;
		}
		else if (numOfBottles < maxBottles)
		{
			createBottle(*iterator, true, storage);
			freeCoords.erase(iterator);
			numOfBottles++;
			std::cout << "num bottles" << numOfBottles << std::endl;
		}
		else if (numOfCandles < maxCandles)
		{
			createCandle(*iterator, true, storage);
			freeCoords.erase(iterator);
			numOfCandles++;
			std::cout << "num candles" << numOfCandles << std::endl;
		}
		else if (numOfCandelabras < maxCandelabras)
		{
			createCandelabra(*iterator, true, storage);
			freeCoords.erase(iterator);
			numOfCandelabras++;
			std::cout << "num candlelabras" << numOfCandelabras << std::endl;
		}
		else if (numOfBags < maxBags)
		{
			createBag(*iterator, true, storage);
			freeCoords.erase(iterator);
			numOfBags++;
			std::cout << "num bags" << numOfBags << std::endl;
		}
		else if (numOfCups < maxCups)
		{
			createCup(*iterator, true, storage);
			freeCoords.erase(iterator);
			numOfCups++;
			std::cout << "num cups" << numOfCups << std::endl;
		}
		else if (numOfBottleCandles < maxBottleCandles)
		{
			createBottleCandle(*iterator, true, storage);
			freeCoords.erase(iterator);
			numOfBottleCandles++;
			std::cout << "num bottle candles" << numOfBottleCandles << std::endl;
		}
		else if (numOfLanterns < maxLanterns)
		{
			createLantern(*iterator, true, storage);
			freeCoords.erase(iterator);
			numOfLanterns++;
			std::cout << "num lanterns" << numOfLanterns << std::endl;
		}
		else if (numOfDeadBodies < maxDeadBodies)
		{
			createDeadBody(*iterator, storage);
			freeCoords.erase(iterator);
			numOfDeadBodies++;
			std::cout << "num dead" << numOfDeadBodies << std::endl;
		}
		else if (numOfSkeletonCages < maxSkeletonCages)
		{
			createSkeletonCage(*iterator, storage);
			freeCoords.erase(iterator);
			numOfSkeletonCages++;
			std::cout << "num skelly" << numOfSkeletonCages << std::endl;
			
		}

		if(numOfBags + numOfBarrels + numOfBottleCandles + numOfBottles + 
			numOfCandelabras + numOfCandles + numOfCups + numOfDeadBodies + numOfLanterns + 
			numOfSkeletonCages == totalProps) {
			allPropsPlaced = true;
		}

		std::cout << "prop iteration" << it << std::endl;
		it++;
	}

}

//void createBarrel(glm::vec3 point, std::vector<cMeshObject*>& storage)
//{
//	cMeshObject* barrel = new cMeshObject();
//	barrel->meshFileName = "assets/models/Props and Decorations/SM_Prop_Barrel_01.ply";
//	barrel->bOverrideVertexModelColour = true;
//	barrel->colourRGB = glm::vec3(0.0f, 0.5f, 0.5f);
//	barrel->position.x = point.x;
//	barrel->position.y = point.y + 2.25;
//	barrel->position.z = point.z;
//	barrel->scale = 1.0f;
//	storage.push_back(barrel);
//
//	std::cout << "Barrel created at position: " << barrel->position.x << ", " << barrel->position.y << ", " << barrel->position.z << std::endl;
//}


void createBarrel(glm::vec3 point, std::vector<cMeshObject*>& storage)
{
	 //Create the barrel base
	cMeshObject* barrel = new cMeshObject();
	barrel->meshFileName = "assets/models/Props and Decorations/SM_Prop_Barrel_01.ply";
	barrel->bOverrideVertexModelColour = true;
	barrel->colourRGB = glm::vec3(0.0f, 0.5f, 0.5f);
	barrel->position.x = point.x;
	barrel->position.y = point.y + 2.75;
	barrel->position.z = point.z;
	barrel->scale = 1.0f;
	storage.push_back(barrel);


	 //If everything else is full, return
	bool allFull = numOfBottles >= maxBottles &&
		numOfCandles >= maxCandles &&
		numOfCandelabras >= maxCandelabras &&
		numOfLanterns >= maxLanterns &&
		numOfBags >= maxBags &&
		numOfCups >= maxCups &&
		numOfBottleCandles >= maxBottleCandles;

	if (allFull)
		return;

	 //Try to place a valid prop on top
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(0, 6); // 7 options

	int attempts = 0;
	while (attempts++ < 15)  // Safety loop
	{
		int choice = dist(gen);

		switch (choice)
		{
		case 0: // Bottle
			if (numOfBottles < maxBottles) {
				createBottle(point, false, storage);
				numOfBottles++;
				return;
			}
			break;
		case 1: // Candle
			if (numOfCandles < maxCandles) {
				createCandle(point, false, storage);
				numOfCandles++;
				return;
			}
			break;
		case 2: // Candelabra
			if (numOfCandelabras < maxCandelabras) {
				createCandelabra(point, false, storage);
				numOfCandelabras++;
				return;
			}
			break;
		case 3: // Lantern
			if (numOfLanterns < maxLanterns) {
				createLantern(point, false, storage);
				numOfLanterns++;
				return;
			}
			break;
		case 4: // Bag
			if (numOfBags < maxBags) {
				createBag(point, false, storage);
				numOfBags++;
				return;
			}
			break;
		case 5: // Cup
			if (numOfCups < maxCups) {
				createCup(point, false, storage);
				numOfCups++;
				return;
			}
			break;
		case 6: // Bottle Candle
			if (numOfBottleCandles < maxBottleCandles) {
				createBottleCandle(point, false, storage);
				numOfBottleCandles++;
				return;
			}
			break;
		}
	}
}

//std::stringstream ss;
//ss << "assets/models/Crystals/SM_Env_Crystals_Cluster_Large_0" << (numOfCrystals + 1) << ".ply";
//crystal->meshFileName = ss.str();
void createCrystal(glm::vec3 point, bool floor,  std::vector<cMeshObject*>& storage) {
	glm::vec3 crystalColor;
	glm::vec4 lightDiffuse;
	glm::vec4 lightSpecular;
	float addHeight = floor ? 0.0 : 5.4;

	if (numOfCrystals == 0) {
		// Red
		crystalColor = glm::vec3(1.0f, 0.1f, 0.1f);
		lightDiffuse = glm::vec4(1.0f, 0.2f, 0.2f, 1.0f);
		lightSpecular = glm::vec4(1.0f, 0.3f, 0.3f, 100.0f);
	}
	else if (numOfCrystals == 1) {
		// Green
		crystalColor = glm::vec3(0.2f, 1.0f, 0.2f);
		lightDiffuse = glm::vec4(0.3f, 1.0f, 0.3f, 1.0f);
		lightSpecular = glm::vec4(0.3f, 1.0f, 0.3f, 100.0f);
	}
	else if (numOfCrystals == 2) {
		// Blue
		crystalColor = glm::vec3(0.3f, 0.7f, 1.0f);
		lightDiffuse = glm::vec4(0.2f, 0.6f, 1.0f, 1.0f);
		lightSpecular = glm::vec4(0.3f, 0.6f, 1.0f, 100.0f);
	}
	else if (numOfCrystals == 3) {
		// Yellow
		crystalColor = glm::vec3(1.0f, 1.0f, 0.2f);
		lightDiffuse = glm::vec4(1.0f, 1.0f, 0.3f, 1.0f);
		lightSpecular = glm::vec4(1.0f, 1.0f, 0.3f, 100.0f);
	}
	else {
		// Purple
		crystalColor = glm::vec3(0.6f, 0.2f, 0.9f);
		lightDiffuse = glm::vec4(0.8f, 0.3f, 1.0f, 1.0f);
		lightSpecular = glm::vec4(0.8f, 0.3f, 1.0f, 100.0f);
	}

	cMeshObject* crystal = new cMeshObject();
	crystal->meshFileName = "assets/models/Crystals/SM_Env_Crystals_Cluster_Large_0" + std::to_string(numOfCrystals + 1)  + ".ply";
	crystal->bOverrideVertexModelColour = true;
	crystal->colourRGB = crystalColor;  
	crystal->position.x = point.x;
	crystal->position.z = point.z;
	crystal->position.y = (numOfCrystals == 0 ? point.y + 3 : point.y + 1.8) + addHeight;
	crystal->orientation.x = 0.0f;
	crystal->scale = numOfCrystals == 0 ? 2.0f : 1.0f;
	storage.push_back(crystal);

	// Create a glowing light effect
	::g_pLights->theLights[11 + numOfCrystals].param2.x = 1.0f; 
	::g_pLights->theLights[11 + numOfCrystals].param1.x = 0.0f;     
	::g_pLights->theLights[11 + numOfCrystals].position = glm::vec4(crystal->position.x, crystal->position.y + 1, crystal->position.z, 1.0f);
	::g_pLights->theLights[11 + numOfCrystals].diffuse = lightDiffuse;
	::g_pLights->theLights[11 + numOfCrystals].specular = lightSpecular;
	::g_pLights->theLights[11 + numOfCrystals].atten.x = 0.0f;
	::g_pLights->theLights[11 + numOfCrystals].atten.y = 0.05f;
	::g_pLights->theLights[11 + numOfCrystals].atten.z = 0.1f;

	crystalCoords.push_back(point);
}

void createBottle(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage) {
	float yOffset = floor ? 0.0f : 5.5f;
	cMeshObject* bottle = new cMeshObject();
	bottle->meshFileName = "assets/models/Props and Decorations/SM_Item_Bottle_01.ply";
	bottle->bOverrideVertexModelColour = true;
	bottle->colourRGB = glm::vec3(0.3f, 0.5f, 0.6f);
	bottle->position.x = point.x;
	bottle->position.y = point.y + 1.3f + yOffset;
	bottle->position.z = point.z;
	bottle->scale = 1.0f;
	storage.push_back(bottle);
}

void createCandle(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage) {
	float yOffset = floor ? 0.0f : 5.5f;
	cMeshObject* candle = new cMeshObject();
	candle->meshFileName = "assets/models/Props and Decorations/SM_Item_Candle_01.ply";
	candle->bOverrideVertexModelColour = true;
	candle->colourRGB = glm::vec3(1.0f, 0.8f, 0.3f);
	candle->position.x = point.x;
	candle->position.y = point.y + 1.5f + yOffset;
	candle->position.z = point.z;
	candle->scale = 1.0f;
	storage.push_back(candle);

	::g_pLights->theLights[currentPropLightIndex].param2.x = 1.0f;
	::g_pLights->theLights[currentPropLightIndex].param1.x = 0.0f;
	::g_pLights->theLights[currentPropLightIndex].position = glm::vec4(candle->position.x, candle->position.y + 1, candle->position.z, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].diffuse = glm::vec4(0.6f, 0.3f, 0.1f, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].specular = glm::vec4(0.5f, 0.27f, 0.0f, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].atten.x = 0.0f;
	::g_pLights->theLights[currentPropLightIndex].atten.y = 0.09f;
	::g_pLights->theLights[currentPropLightIndex].atten.z = 0.1f;

	currentPropLightIndex++;
}

void createCandelabra(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage) {
	float yOffset = floor ? 0.0f : 5.5f;
	cMeshObject* obj = new cMeshObject();
	obj->meshFileName = "assets/models/Props and Decorations/SM_Item_Candelabra_02.ply";
	obj->bOverrideVertexModelColour = true;
	obj->colourRGB = glm::vec3(0.5f, 0.4f, 0.2f);
	obj->position.x = point.x;
	obj->position.y = point.y + 1.0f + yOffset;
	obj->position.z = point.z;
	obj->scale = 1.0f;
	storage.push_back(obj);

	::g_pLights->theLights[currentPropLightIndex].param2.x = 1.0f;
	::g_pLights->theLights[currentPropLightIndex].param1.x = 0.0f;
	::g_pLights->theLights[currentPropLightIndex].position = glm::vec4(obj->position.x, obj->position.y + 1, obj->position.z, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].diffuse = glm::vec4(0.6f, 0.3f, 0.1f, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].specular = glm::vec4(0.5f, 0.27f, 0.0f, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].atten.x = 0.0f;
	::g_pLights->theLights[currentPropLightIndex].atten.y = 0.05f;
	::g_pLights->theLights[currentPropLightIndex].atten.z = 0.1f;

	currentPropLightIndex++;
}

void createBag(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage) {
	float yOffset = floor ? 0.0f : 5.5f;
	cMeshObject* bag = new cMeshObject();
	bag->meshFileName = "assets/models/Props and Decorations/SM_Item_Bag_02.ply";
	bag->bOverrideVertexModelColour = true;
	bag->colourRGB = glm::vec3(0.4f, 0.2f, 0.1f);
	bag->position.x = point.x;
	bag->position.y = point.y + 1.1f + yOffset;
	bag->position.z = point.z;
	bag->scale = 1.0f;
	storage.push_back(bag);
}

void createCup(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage) {
	float yOffset = floor ? 0.0f : 5.5f;
	cMeshObject* cup = new cMeshObject();
	cup->meshFileName = "assets/models/Props and Decorations/SM_Item_Chalice_01.ply";
	cup->bOverrideVertexModelColour = true;
	cup->colourRGB = glm::vec3(1.0f, 1.0f, 0.5f);
	cup->position.x = point.x;
	cup->position.y = point.y + 1.1f + yOffset;
	cup->position.z = point.z;
	cup->scale = 1.0f;
	storage.push_back(cup);
}

void createBottleCandle(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage) {
	float yOffset = floor ? 0.0f : 5.4f; // This one is meant for floor
	cMeshObject* obj = new cMeshObject();
	obj->meshFileName = "assets/models/Props and Decorations/SM_Item_Bottle_Candle_01.ply";
	obj->bOverrideVertexModelColour = true;
	obj->colourRGB = glm::vec3(0.9f, 0.6f, 0.3f);
	obj->position.x = point.x;
	obj->position.y = point.y + 1.4f + yOffset;
	obj->position.z = point.z;
	obj->scale = 1.0f;
	storage.push_back(obj);

	::g_pLights->theLights[currentPropLightIndex].param2.x = 1.0f;
	::g_pLights->theLights[currentPropLightIndex].param1.x = 0.0f;
	::g_pLights->theLights[currentPropLightIndex].position = glm::vec4(obj->position.x, obj->position.y + 1, obj->position.z, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].diffuse = glm::vec4(0.6f, 0.3f, 0.1f, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].specular = glm::vec4(0.5f, 0.27f, 0.0f, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].atten.x = 0.0f;
	::g_pLights->theLights[currentPropLightIndex].atten.y = 0.09f;
	::g_pLights->theLights[currentPropLightIndex].atten.z = 0.1f;

	currentPropLightIndex++;
}

void createLantern(glm::vec3 point, bool floor, std::vector<cMeshObject*>& storage) {
	float yOffset = floor ? 0.0f : 5.5f;
	cMeshObject* obj = new cMeshObject();
	obj->meshFileName = "assets/models/Props and Decorations/SM_Prop_Lantern_01.ply";
	obj->bOverrideVertexModelColour = true;
	obj->colourRGB = glm::vec3(1.0f, 0.85f, 0.4f);
	obj->position.x = point.x;
	obj->position.y = point.y + 1.0f + yOffset;
	obj->position.z = point.z;
	obj->scale = 1.0f;
	storage.push_back(obj);

	cMeshObject* candle = new cMeshObject();
	candle->meshFileName = "assets/models/Torches/kerzenflamme2_v3.ply";
	candle->bOverrideVertexModelColour = true;
	candle->colourRGB = glm::vec3(1.0f, 0.5f, 0.0f);
	candle->position.x = obj->position.x;
	candle->position.z = obj->position.z;
	candle->position.y = obj->position.y;
	candle->orientation.y = obj->orientation.y;
	candle->scale = 1.0f;
	storage.push_back(candle);

	::g_pLights->theLights[currentPropLightIndex].param2.x = 1.0f;
	::g_pLights->theLights[currentPropLightIndex].param1.x = 0.0f;
	::g_pLights->theLights[currentPropLightIndex].position = glm::vec4(obj->position.x, obj->position.y, obj->position.z, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].diffuse = glm::vec4(0.6f, 0.3f, 0.1f, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].specular = glm::vec4(0.5f, 0.27f, 0.0f, 1.0f);
	::g_pLights->theLights[currentPropLightIndex].atten.x = 0.0f;
	::g_pLights->theLights[currentPropLightIndex].atten.y = 0.09f;
	::g_pLights->theLights[currentPropLightIndex].atten.z = 0.1f;

	currentPropLightIndex++;
}

void createDeadBody(glm::vec3 point, std::vector<cMeshObject*>& storage) 
{
	cMeshObject* corpse = new cMeshObject();
	corpse->meshFileName = "assets/models/Dead bodies, etc/SM_Prop_DeadBody_Dwarf_04.ply";
	corpse->bOverrideVertexModelColour = true;
	corpse->colourRGB = glm::vec3(0.6f, 0.2f, 0.2f); 
	corpse->position.x = point.x;
	corpse->position.y = point.y + 3.0f;
	corpse->position.z = point.z;
	corpse->scale = 1.0f;
	storage.push_back(corpse);
	
}

void createSkeletonCage(glm::vec3 point, std::vector<cMeshObject*>& storage) {
	std::cout << "Creating skeleton cage at position: " << point.x << ", " << point.y << ", " << point.z << std::endl;
	cMeshObject* cage = new cMeshObject();
	cage->meshFileName = "assets/models/Dead bodies, etc/SM_Prop_Skeleton_Cage_01.ply";
	cage->bOverrideVertexModelColour = true;
	cage->colourRGB = glm::vec3(1.0f, 0.96f, 0.84f);
	cage->position.x = point.x;
	cage->position.y = point.y + 2.0f;
	cage->position.z = point.z;
	cage->scale = 1.0f;
	storage.push_back(cage);
	
	skellyCoords.push_back(point);
}