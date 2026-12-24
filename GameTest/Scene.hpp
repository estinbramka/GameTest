#pragma once
#include <raylib.h>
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
        std::map<std::string, Model> models;
		Model loadModel(std::string path, std::string modelName);
		Model getModel(std::string modelName);
		void drawModel(Model model, int gridX, int gridY);
		void drawScene(int playerPos);
    };
}