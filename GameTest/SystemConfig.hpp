#pragma once
#include <raylib.h>
namespace app {

	class SystemConfig
	{
	public:
		SystemConfig(Camera3D* camera);
		~SystemConfig();
		void update();
		bool isShowFps();
		void setupWindow();

	private:
		Camera3D* camera;
		bool showFps = true;
	};
}
