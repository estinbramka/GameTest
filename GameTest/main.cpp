#include "raylib.h"
#include <iostream>
#include "Camera.hpp"
#include "Scene.hpp"
#include "SystemConfig.hpp"

int main(void)
{
    app::Camera camera;
    app::SystemConfig systemConfig(&camera.getCamera());
    app::Scene scene;
	systemConfig.setupWindow();
	scene.setupModels();

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
		systemConfig.update();
        // Draw
        BeginDrawing();
        
		BeginMode3D(camera.getCamera());

		scene.update();

        EndMode3D();

        if (systemConfig.isShowFps()) DrawFPS(10, 10);

        EndDrawing();
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
