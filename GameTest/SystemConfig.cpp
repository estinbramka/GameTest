#include "SystemConfig.hpp"
namespace app {
	SystemConfig::SystemConfig(Camera3D* camera)
	{
		this->camera = camera;
	}
	SystemConfig::~SystemConfig()
	{
	}
	void SystemConfig::update()
	{
		UpdateCamera(this->camera, CAMERA_FIRST_PERSON);
		if (IsKeyDown(KEY_LEFT_ALT) && IsKeyPressed(KEY_ENTER))
		{
			ToggleFullscreen();
		}
		if (IsKeyPressed(KEY_F3)) {
			showFps = !showFps;
		}
	}
	bool SystemConfig::isShowFps()
	{
		return showFps;
	}
	void SystemConfig::setupWindow()
	{
		// Initialization
		const int virtualWidth = 1280;
		const int virtualHeight = 720;

		SetConfigFlags(FLAG_WINDOW_RESIZABLE);
		InitWindow(virtualWidth, virtualHeight, "raylib GameTest");

		SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
		DisableCursor();
		MaximizeWindow();
	}
}