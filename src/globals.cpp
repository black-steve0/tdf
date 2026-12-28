#include "globals.h"
#include "external/glfw/include/GLFW/glfw3.h"
#include <raylib.h>
#include <stdio.h>
#include <iostream>

bool quitRequested = false;
bool inGame = false;
bool running = false;

namespace Window {
	int windowWidth = 1280;
	int windowHeight = 720;

	int preferredWidth = 1280;
	int preferredHeight = 720;
	int preferredRefreshRate = 60;
	
	int refreshRate = 60;
	bool fullscreen = false;
	bool vsync = true;
	
	
	bool resized = false;
	bool refreshRateChanged = false;

	void Fullscreen(bool p_fullscreen) {
		ToggleFullscreen();
		fullscreen = p_fullscreen;

		if (!IsWindowFullscreen()) {
			windowWidth = preferredWidth;
			windowHeight = preferredHeight;
			SetWindowSize(windowWidth, windowHeight);
		}
		resized = true;
	}

	void ChangeRefreshRate(int rate) {
		preferredRefreshRate = rate;
		
		int monitor = GetCurrentMonitor();
		if (GetMonitorRefreshRate(monitor) < rate) return;

		refreshRate = rate;
		if (vsync) {
			refreshRate = GetMonitorRefreshRate(monitor);
			std::printf("Monitor refresh rate: %d\n", refreshRate);
		}
		std::printf("current refresh rate: %d\n", refreshRate);
		SetTargetFPS(refreshRate);
		refreshRateChanged = true;
	}

	void ToggleVsync(bool p_vsync) {
		vsync = p_vsync;

		if (!vsync) {
			SetTargetFPS(preferredRefreshRate);
		}
		
		refreshRateChanged = true;
	}

	void ChangeResolution(int width, int height) {
		preferredWidth = width;
		preferredHeight = height;
		
		int monitor = GetCurrentMonitor();
		if (GetMonitorWidth(monitor) < width) return;
		if (GetMonitorHeight(monitor) < height) return;
		
		windowWidth = width;
		windowHeight = height;
		if (IsWindowFullscreen()) {
			windowWidth = GetMonitorWidth(monitor);
			windowHeight = GetMonitorHeight(monitor);
		}
		SetWindowSize(windowWidth, windowHeight);
		resized = true;
	}
}
