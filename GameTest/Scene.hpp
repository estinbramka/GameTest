#pragma once
#include <raylib.h>

namespace app {

    class Scene
    {
    public:
        Scene();
        ~Scene();
        void update();

    private:
        Vector3 cubePosition = { 0.0f, 0.0f, 0.0f };
    };
}