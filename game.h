
#define ROWS 8
#define CLOS 8
#define ROWSA 7
#define CLOSA 7
#define ROWSB 6
#define CLOSB 6
#define ROWSC 5
#define CLOSC 5


char name[64];
const int init_x = 17;
const int init_y = 274;
const int length = 52;
const int distance = 5;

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
block map[ROWS + 2][CLOS + 2];
block map1[ROWS][CLOS];
axis click[2];
axis batchClick[2];
int count;
int score;
void initBlock();


bool ismoving;
bool isSwap;
void exchange(axis first, axis second);
void userClick();
void check();
void move();
void huanyuan();
void xiaochu();
void updateGame();