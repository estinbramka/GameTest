#include "Scene.hpp"

namespace app {
    Scene::Scene()
    {
        assetsPath = GetApplicationDirectory();
        assetsPath = assetsPath + "../../Assets/";
    }

    Scene::~Scene()
    {

    }

    void Scene::setupModels()
    {
        loadModel("RoadTiles/GLB/terrain-grass.glb", "terrain-grass");
        loadModel("RoadTiles/GLB/terrain-road.glb", "terrain-road");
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

	void Scene::drawScene(int playerPos)
	{
		int roadLength = 50;
		int grassLength = 10;
		for (int i = playerPos-10; i < playerPos+roadLength; i++)
		{
			drawModel(getModel("terrain-road"), i, 0);
			for (int j = 1; j < grassLength; j++)
			{
				drawModel(getModel("terrain-grass"), i, j);
			}
			for (int j = -1; j > -grassLength; j--)
			{
				drawModel(getModel("terrain-grass"), i, j);
			}
		}
		DrawGrid(100, 1.0f);
	}

    void Scene::update()
    {
        ClearBackground(RAYWHITE);

		drawScene(0);
    }
}