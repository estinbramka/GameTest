#include "Scene.hpp"

namespace app {
    Scene::Scene()
    {
        assetsPath = GetApplicationDirectory();
        assetsPath = assetsPath + "../../Assets/";
		for (int i = 0; i < treeMap.size(); i++)
		{
			for (int j = 0; j < treeMap[i].size(); j++)
			{
				if (rand() % 2 == 0) {
					treeMap[i][j] = true;
				}
				else
				{
					treeMap[i][j] = false;
				}
				if (j == grassSideLength - 1)
				{
					treeMap[i][j] = false;
				}
			}
		}
    }

    Scene::~Scene()
    {

    }

    void Scene::setupModels()
    {
        loadModel("RoadTiles/GLB/terrain-grass.glb", "terrain-grass");
		loadModel("RoadTiles/GLB/terrain-road.glb", "terrain-road");
		loadModel("RoadTiles/GLB/tree.glb", "tree");
    }

	Model Scene::loadModel(std::string path, std::string modelName)
	{
        const char* modelPath = TextFormat("%s/%s", assetsPath.c_str(), path.c_str());
        Model model = LoadModel(modelPath);
        models[modelName] = model;
		return model;
	}

	Model Scene::getModel(std::string modelName)
	{
		return models[modelName];
	}

	void Scene::drawModel(Model model, int gridX, int gridY)
	{
		float scale = 1.0f;
		float scaleX = 1.0f * scale;
		float scaleY = 1.0f * scale;
		Vector3 position = { scaleX * (float)gridX, 0.0f, scaleY * (float)gridY };
		position.x = position.x + originPosition.x;
		position.y = position.y + originPosition.y;
		position.z = position.z + originPosition.z;
		DrawModel(model, position, scale, WHITE);
	}

	void Scene::drawGround(int playerPos)
	{
		for (int i = playerPos-roadBehindLength; i < playerPos+roadAheadLength; i++)
		{
			drawModel(getModel("terrain-road"), i, 0);
			for (int j = 1; j < grassSideLength; j++)
			{
				drawModel(getModel("terrain-grass"), i, j);
			}
			for (int j = -1; j > -grassSideLength; j--)
			{
				drawModel(getModel("terrain-grass"), i, j);
			}
		}
		//DrawGrid(100, 1.0f);
	}

	void Scene::drawTrees(int playerPos) 
	{
		if (playerPos != lastPlayerPos)
		{
			lastPlayerPos = playerPos;
			for (int i = 1; i < treeMap.size(); i++)
			{
				for (int j = 0; j < treeMap[i].size(); j++)
				{
					treeMap[i - 1][j] = treeMap[i][j];
				}
			}
			for (int j = 0; j < treeMap[treeMap.size() - 1].size(); j++)
			{
				if (rand() % 2 == 0) {
					treeMap[treeMap.size() - 1][j] = true;
				}
				else
				{
					treeMap[treeMap.size() - 1][j] = false;
				}
				if (j == grassSideLength - 1)
				{
					treeMap[treeMap.size() - 1][j] = false;
				}
			}
		}
		for (int i = 0; i < treeMap.size(); i++)
		{
			for (int j = 0; j < treeMap[i].size(); j++)
			{
				if (treeMap[i][j])
				{
					int treePosX = i - roadBehindLength + playerPos;
					int treePosY = j - grassSideLength + 1;
					DrawModel(getModel("tree"), { (float)treePosX, 0.15, (float)treePosY }, 1.0f, { 200, 200, 200, 255 });
				}
			}
		}
	}

    void Scene::update()
    {
        ClearBackground(SKYBLUE);

		timer += GetFrameTime();
		if (timer >= 1.0f)
		{
			timer -= 1.0f;
			playerPos++;
		}
		drawGround(playerPos);
		drawTrees(playerPos);
    }
}