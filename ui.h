#pragma once
#define ROWS 8
#define CLOS 8
#define WIDTH 480
#define HEIGHT 800
#define TEXTBOX_WIDTH 240
#define TEXTBOX_HEIGHT 30
#define BUTTON_WIDTH 80
#define BUTTON_HEIGHT 30
#define WIDTH 485
#define HEIGHT 917

IMAGE image;
IMAGE blocks[7];
char name[64];
const int init_x = 17;
const int init_y = 274;
const int length = 52;
const int distance = 5;
int choose1 = 0;
int choose2 = 0;



typedef struct {
    int type;
    int row, col;
    int x, y;
    int tmd;
    int match;
    bool isAnimating;  // 新增字段，用来标记方块是否正在播放动画
    int animFrame;  // 新增字段，记录动画的当前帧
}block;

typedef struct {
	int row;
	int col;
}axis;
block map[ROWS+2][CLOS+2];
block map1[ROWS][CLOS];
axis click[2];
axis batchClick[2];
int count;
int score;
void initBlock();