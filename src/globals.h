#pragma once

extern bool quitRequested;
extern bool inGame;
extern bool running;

namespace Window {
	extern int windowWidth;
	extern int windowHeight;
	extern int refreshRate;
	extern bool fullscreen;	
	extern bool vsync;
	
	extern bool resized;
	extern bool refreshRateChanged;
	
	extern void Fullscreen(bool fullscreen);
	extern void ChangeResolution(int width, int height);
	extern void ChangeRefreshRate(int rate);
	extern void ToggleVsync(bool vsync);
}
