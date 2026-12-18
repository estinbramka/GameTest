#include "Scene.hpp"

namespace app {
    Scene::Scene()
    {

    }

    Scene::~Scene()
    {

    }

    void Scene::update()
    {
        ClearBackground(RAYWHITE);

        DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);
        DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, MAROON);

        DrawGrid(10, 1.0f);
    }
}