#include "tools.h"
#include "sound.h"
#pragma comment(lib,"winmm.lib")


void playBackground() {
	mciSendString("play bg.mp3 repeat", 0, 0, 0);
}

void playSwapEffect() {
	PlaySound("swap.wav", 0, SND_FILENAME | SND_ASYNC);
}

void playXiaochuEffect() {
	playSound("xiaochu.mp3");
}
