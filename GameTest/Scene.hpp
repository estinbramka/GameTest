#pragma once
#include <raylib.h>
#include <array>
#include <string>
#include <map>

namespace app {

    class Scene
    {
    public:
        Scene();
        ~Scene();
		void setupModels();
        void update();

    private:
        std::string assetsPath;
        Vector3 originPosition = { 0.0f, 0.0f, 0.0f };
        static const int roadAheadLength = 10;
		static const int roadBehindLength = 2;
		static const int grassSideLength = 7;
        std::array<std::array<bool, grassSideLength * 2 - 1>, roadAheadLength + roadBehindLength> treeMap;
		float timer = 0.0f;
		int playerPos = 0;
		int lastPlayerPos = 0;
        std::map<std::string, Model> models;
		Model loadModel(std::string path, std::string modelName);
		Model getModel(std::string modelName);
		void drawModel(Model model, int gridX, int gridY);
		void drawGround(int playerPos);
		void drawTrees(int playerPos);
    };
}