#pragma once
#include <raylib.h>

namespace app {

    class Camera
    {
		public:
			Camera();
			~Camera();
			Camera3D& getCamera();
		private:
            Camera3D camera;
    };
}