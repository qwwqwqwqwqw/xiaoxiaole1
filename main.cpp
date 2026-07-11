#include <stdio.h>
#include <graphics.h>
#include "ui.h"
#include "tools.h"
#include <time.h>
#include "animation.h"
#include <mmsystem.h>
#include <conio.h>
#pragma comment(lib,"winmm.lib")



void playWorldBackground() {
	mciSendString("play worldbg.mp3 repeat", 0, 0, 0);
}


void playBackground() {
	mciSendString("play bg.mp3 repeat", 0, 0, 0);
}

void playSwapEffect() {
	PlaySound("swap.wav", 0, SND_FILENAME | SND_ASYNC);
}

void playXiaochuEffect() {
	playSound("xiaochu.mp3");
}




void initBlock() {
	
	srand(time(NULL));
	for (int i = 0;i < 12;i++) {
		sprintf_s(name, sizeof(name), "bash\\%d.png", i+1);
		loadimage(&effectImg[i], name, length, length, true);
	}

	for (int i=1;i <= 6;i++) {
		sprintf_s(name,sizeof(name), "%d.png",i);
		loadimage(&blocks[i], name, length, length, true);
	}

	for (int i = 1+choose1;i <= ROWS-choose1;i++) {
		for (int j = 1+choose1;j <= CLOS-choose1;j++) {
			map[i][j].type = rand()%(6-choose2)+1;
			map[i][j].row = i;
			map[i][j].col = j;
			map[i][j].x = init_x + (j - 1) * (length + distance);
			map[i][j].y = init_y + (i - 1) * (length + distance);
			map[i][j].match = 0;
			map[i][j].tmd = 255;
			map[i][j].isAnimating = false;
			map[i][j].animFrame = 0;
			map1[i - 1][j - 1].x = map[i][j].x;
			map1[i - 1][j - 1].y = map[i][j].y;
			
		}

	}
}




void init() {
	count = 0;
	score = 0;
	ismoving = false;
	isSwap = false;
	initgraph(WIDTH, HEIGHT);
	loadimage(&image, "bg2.png");
	loadimage(&blocks[0], "ice_block.png", length, length, true);
	setFont("Segoe UI Black", 20, 40);

	initBlock();
	playBackground();

	
}

void updateWindow() {
	BeginBatchDraw();
	putimage(0, 0, &image);
	for (int i = 0+choose1;i < ROWS-choose1;i++) {
		for (int j = 0+choose1;j < CLOS-choose1;j++) {
			putimageTMD(map1[i][j].x, map1[i][j].y, &blocks[0],140);
		}

		}

		for (int i = 1+choose1;i <= ROWS-choose1;i++) {
			for (int j = 1+choose1;j <= CLOS-choose1;j++) {
				IMAGE* img = &blocks[map[i][j].type];
				putimageTMD(map[i][j].x, map[i][j].y, img,map[i][j].tmd);
			}

		}

		// 渲染动画效果
		for (int i = 1+choose1; i <= ROWS-choose1; i++) {
			for (int j = 1+choose1; j <= CLOS-choose1; j++) {
				if (map[i][j].isAnimating) {
					// 如果方块正在播放动画
					int animFrame = map[i][j].animFrame;  // 获取当前动画帧
					IMAGE* animImg = &effectImg[animFrame];  // 获取当前动画帧的图片
					putimageTMD(map[i][j].x, map[i][j].y, animImg, 255);  // 渲染动画帧

					// 更新动画帧
					if (animFrame < 11) {  // 12帧动画
						map[i][j].animFrame++;
					}
					else {
						// 动画播放完毕，停止动画
						map[i][j].isAnimating = false;
					}
				}
			}
		}





		char scoreStr[16];
		sprintf_s(scoreStr, sizeof(scoreStr), "%d", score);
		int x = 394 + (75 - strlen(scoreStr) * 20) / 2;
		outtextxy(x, 60, scoreStr);
		EndBatchDraw();
}

void userClick() {
	ExMessage msg;
	if (peekmessage(&msg)&&msg.message==WM_LBUTTONDOWN) {
		if (msg.x < init_x+choose1*length+distance||msg.y<init_y+choose1*length+distance)return;
		int col = (msg.x - init_x) / (length + distance) + 1;
		int row = (msg.y - init_y) / (length + distance) + 1;
		if (col > ROWS -choose1|| row > ROWS-choose1)return;
		//printf("%d,%d", row, col);
		click[count] = { row,col };
		count++;
		if (count == 2) {
			if (abs(click[0].row - click[1].row) + abs(click[0].col - click[1].col) == 1) {
				exchange(click[0],click[1]);
				isSwap = true;
				//播放音效
				playSwapEffect();
			}
			count = 0;

		}
	}
}

void exchange(axis first, axis second) {
	block temp = map[first.row][first.col];
	map[first.row][first.col] = map[second.row][second.col];
	map[second.row][second.col] = temp;


	map[first.row][first.col].row = first.row;
	map[first.row][first.col].col = first.col;
	map[second.row][second.col].row = second.row;
	map[second.row][second.col].col = second.col;
}

void move() {
	ismoving = false;
	for (int i = ROWS-choose1;i >= 1+choose1;i--) {
		for (int j = 1+choose1;j <= CLOS-choose1;j++) {
			block* p = &map[i][j];

			
				int x = init_x + (p->col - 1) * (length + distance);
				int y = init_y + (p->row - 1) * (length + distance);
				int dx, dy;
			for (int k = 0;k < 10;k++) {

				 dx = p->x - x;
				 dy = p->y - y;

				if (dx) p->x -= dx / abs(dx);
				if (dy) p->y -= dy / abs(dy);
			}
			if (dx || dy) ismoving = true;
		}
	}

}

void huanyuan() {
	if (isSwap && !ismoving) {
		int count = 0;
		for (int i = 1+choose1;i <= ROWS-choose1;i++) {
			for (int j = 1+choose1;j <= CLOS-choose1;j++) {
				count += map[i][j].match;
			}
		}
		if (count==0) {
			exchange(click[0], click[1]);
		}


		isSwap = false;
	}

}

void check() {
	for (int i = 1+choose1; i <= ROWS-choose1;i++) {
		for (int j = 1+choose1; j <= CLOS-choose1;j++) {
			if (map[i][j].type==map[i+1][j].type&&map[i][j].type==map[i-1][j].type) {
				map[i][j].match++;
				map[i + 1][j].match++;
				map[i - 1][j].match++;
				map[i][j].isAnimating = true;
				map[i + 1][j].isAnimating = true;
				map[i - 1][j].isAnimating = true;
			}
			if (map[i][j].type == map[i][j+1].type && map[i][j].type == map[i][j-1].type) {
				map[i][j].match++;
				map[i][j+1].match++;
				map[i][j-1].match++;
				map[i][j].isAnimating = true;
				map[i][j + 1].isAnimating = true;
				map[i][j - 1].isAnimating = true;
			}

		}
	}

}

void xiaochu() {
	bool flag = false;
	for (int i = 1+choose1;i <= ROWS-choose1;i++) {
		for (int j = 1+choose1;j <= CLOS-choose1;j++) {
			if (map[i][j].match && map[i][j].tmd > 10) {
				if (map[i][j].tmd == 255) {
					flag = true;
				}
				map[i][j].tmd -= 10;
				ismoving = true;

			}
		}
	}
	if (flag)playXiaochuEffect();

}

void updateGame() {
	for (int i = ROWS-choose1; i >=1+choose1; i--) {
		for (int j=1+choose1;j <= CLOS-choose1;j++) {
			if (map[i][j].match) {
				for (int k = i - 1;k >= 1+choose1;k--) {
					if (map[k][j].match==0) {
						axis first = { k,j };
						axis second = { i,j };
						exchange(first,second);
						break;
					}
				}
			}
		}
	}

	for (int j = 1+choose1;j <= CLOS-choose1;j++) {
		int n = 0;
		for (int i = ROWS-choose1;i >= 1+choose1;i--) {
			if (map[i][j].match) {
				map[i][j].type = rand() % 6 + 1;
				map[i][j].y = init_y - (n + 1) * (length + distance);
				map[i][j].match = 0;
				map[i][j].tmd = 255;
				map[i][j].isAnimating = false;
				map[i][j].animFrame = 0;
				n++;
			}
		}
		score += n;
	}
	 

}






void drawUI(const char* username, const char* password, int selectedButton) {
	// Set background color and clear device
	BeginBatchDraw();
	setbkcolor(WHITE);
	cleardevice();
	// Draw background image
	IMAGE img;
	loadimage(&img, "background.png"); // Load image
	putimage(0, 0, &img); // Display image

	// Draw username label and textbox
	setfillcolor(RGB(240, 240, 240)); // Light gray
	fillrectangle(120, 200, 120 + TEXTBOX_WIDTH, 200 + TEXTBOX_HEIGHT); // Username textbox position
	setcolor(RGB(180, 180, 180)); // Border color
	rectangle(120, 200, 120 + TEXTBOX_WIDTH, 200 + TEXTBOX_HEIGHT); // Username textbox border
	setcolor(BLACK); // Text color
	outtextxy(60, 215, "账号:"); // Username label position
	outtextxy(125, 210, username); // Display username text

	// Draw password label and textbox
	fillrectangle(120, 260, 120 + TEXTBOX_WIDTH, 260 + TEXTBOX_HEIGHT); // Password textbox position
	rectangle(120, 260, 120 + TEXTBOX_WIDTH, 260 + TEXTBOX_HEIGHT); // Password textbox border
	outtextxy(60, 275, "密码:"); // Password label position
	outtextxy(125, 270, password); // Display password text

	// Draw buttons
	setfillcolor(selectedButton == 0 ? RGB(200, 200, 255) : RGB(240, 240, 240)); // Selected color
	fillrectangle(120, 320, 120 + BUTTON_WIDTH, 320 + BUTTON_HEIGHT); // Login button
	setcolor(RGB(180, 180, 180)); // Border color
	rectangle(120, 320, 120 + BUTTON_WIDTH, 320 + BUTTON_HEIGHT); // Login button border
	outtextxy(145, 325, "登录"); // Login text
	setfillcolor(selectedButton == 1 ? RGB(200, 200, 255) : RGB(240, 240, 240)); // Selected color
	fillrectangle(220, 320, 220 + BUTTON_WIDTH, 320 + BUTTON_HEIGHT); // Register button
	setcolor(RGB(180, 180, 180)); // Border color
	rectangle(220, 320, 220 + BUTTON_WIDTH, 320 + BUTTON_HEIGHT); // Register button border
	outtextxy(245, 325, "注册"); // Register text
	EndBatchDraw();
}

// Draw level selection screen
void drawLevelSelection() {
	BeginBatchDraw();
	playWorldBackground();
	// Set background color and clear device
	setbkcolor(WHITE);
	cleardevice();
	// Draw background image
	IMAGE img;
	loadimage(&img, "background.png"); // Load image
	putimage(0, 0, &img); // Display image

	// Draw level buttons
	setfillcolor(RGB(240, 240, 240)); // Light gray for inactive button
	fillrectangle(120, 200, 120 + BUTTON_WIDTH, 200 + BUTTON_HEIGHT); // Level 1 button
	setcolor(RGB(180, 180, 180)); // Border color
	rectangle(120, 200, 120 + BUTTON_WIDTH, 200 + BUTTON_HEIGHT); // Border
	outtextxy(145, 210, "关卡 1"); // Button text

	fillrectangle(120, 270, 120 + BUTTON_WIDTH, 270 + BUTTON_HEIGHT); // Level 2 button
	rectangle(120, 270, 120 + BUTTON_WIDTH, 270 + BUTTON_HEIGHT); // Border
	outtextxy(145, 280, "关卡 2"); // Button text

	fillrectangle(120, 340, 120 + BUTTON_WIDTH, 340 + BUTTON_HEIGHT); // Level 3 button
	rectangle(120, 340, 120 + BUTTON_WIDTH, 340 + BUTTON_HEIGHT); // Border
	outtextxy(145, 350, "关卡 3"); // Button text

	fillrectangle(120, 410, 120 + BUTTON_WIDTH, 410 + BUTTON_HEIGHT); // Level 4 button
	rectangle(120, 410, 120 + BUTTON_WIDTH, 410 + BUTTON_HEIGHT); // Border
	outtextxy(145, 420, "关卡 4"); // Button text
	EndBatchDraw();
}

// Save username and password to file
void saveUserToFile(const char* username, const char* password) {
	FILE* file = NULL;
	errno_t err = fopen_s(&file, "users.txt", "a"); // Append mode
	if (err == 0 && file != NULL) {  // File opened successfully
		fprintf(file, "%s %s\n", username, password); // Save username and password
		fclose(file);
	}
	else {
		printf("无法打开文件进行保存\n");
	}
}

// Validate user from file
int validateUser(const char* username, const char* password) {
	FILE* file = NULL;
	errno_t err = fopen_s(&file, "users.txt", "r"); // Open file in read mode
	char storedUsername[100], storedPassword[100];
	if (err != 0 || file == NULL) {
		return 0; // File does not exist or failed to open, return failure
	}
	while (fscanf_s(file, "%s %s", storedUsername, sizeof(storedUsername), storedPassword, sizeof(storedPassword)) != EOF) {
		if (strcmp(username, storedUsername) == 0 && strcmp(password, storedPassword) == 0) {
			fclose(file);
			return 1; // Found matching username and password
		}
	}
	fclose(file);
	return 0; // Not found
}

// Check if mouse is over a button
int isMouseOverButton(int mouseX, int mouseY, int buttonX, int buttonY) {
	return mouseX >= buttonX && mouseX <= buttonX + BUTTON_WIDTH &&
		mouseY >= buttonY && mouseY <= buttonY + BUTTON_HEIGHT;
}

int main() {
	initgraph(WIDTH, HEIGHT); // Initialize graphics window
	char username[100] = ""; // Buffer for username
	char password[100] = ""; // Buffer for password
	int selectedTextbox = -1; // Track which textbox is selected (-1 for none)
	int selectedButton = -1; // Track which button is selected
	int mouseX, mouseY; // Mouse coordinates
	char key; // Variable for keyboard input

	int loggedIn = 0; // Flag to track if the user has logged in

	while (1) {
		if (!loggedIn) {
			drawUI(username, password, selectedButton); // Draw login UI

			// Get mouse position and check for click
			if (MouseHit()) {
				MOUSEMSG msg = GetMouseMsg();
				if (msg.uMsg == WM_LBUTTONDOWN) { // Left mouse button down
					mouseX = msg.x;
					mouseY = msg.y;
					// Check if user clicked inside username textbox
					if (mouseX >= 120 && mouseX <= 120 + TEXTBOX_WIDTH &&
						mouseY >= 200 && mouseY <= 200 + TEXTBOX_HEIGHT) {
						selectedTextbox = 0; // Select username textbox
					}
					// Check if user clicked inside password textbox
					else if (mouseX >= 120 && mouseX <= 120 + TEXTBOX_WIDTH &&
						mouseY >= 260 && mouseY <= 260 + TEXTBOX_HEIGHT) {
						selectedTextbox = 1; // Select password textbox
					}
					// Check if user clicked on login button
					else if (isMouseOverButton(mouseX, mouseY, 120, 320)) {
						if (validateUser(username, password)) {
							outtextxy(60, 370, "登录成功!");
							loggedIn = 1; // User logged in
							Sleep(2000); // Display message for 2 seconds
						}
						else {
							outtextxy(60, 370, "登录失败! 用户名或密码错误.");
							Sleep(2000); // Display message for 2 seconds
						}
					}
					// Check if user clicked on register button
					else if (isMouseOverButton(mouseX, mouseY, 220, 320)) {
						saveUserToFile(username, password);
						outtextxy(60, 370, "注册成功!");
						Sleep(2000); // Display message for 2 seconds
					}
					// If clicked elsewhere, deselect textboxes
					else {
						selectedTextbox = -1; // Deselect any textbox
					}
				}
			}

			// Handle keyboard input for selected textbox
			if (selectedTextbox != -1) {
				if (_kbhit()) { // Check if a key was pressed
					key = _getch(); // Get the key pressed

					if (key == 13) { // Enter key
						selectedTextbox = -1; // Deselect textbox on Enter
					}
					else if (key == 8) { // Backspace key
						if (selectedTextbox == 0 && strlen(username) > 0) {
							username[strlen(username) - 1] = '\0'; // Remove last character
						}
						else if (selectedTextbox == 1 && strlen(password) > 0) {
							password[strlen(password) - 1] = '\0'; // Remove last character
						}
					}
					else if (strlen(username) < sizeof(username) - 1 && selectedTextbox == 0) {
						username[strlen(username)] = key; // Add character to username
						username[strlen(username) + 1] = '\0'; // Null terminate
					}
					else if (strlen(password) < sizeof(password) - 1 && selectedTextbox == 1) {
						password[strlen(password)] = key; // Add character to password
						password[strlen(password) + 1] = '\0'; // Null terminate
					}
				}
			}
		}
		else {
			// User has logged in, now show the level selection screen
			drawLevelSelection();

			// Get mouse position and check for click
			if (MouseHit()) {
				MOUSEMSG msg = GetMouseMsg();
				if (msg.uMsg == WM_LBUTTONDOWN) { // Left mouse button down
					mouseX = msg.x;
					mouseY = msg.y;

					// Check if user clicked on any of the level buttons
					if (isMouseOverButton(mouseX, mouseY, 120, 200)) {
						mciSendString("close worldbg.mp3", 0, 0, 0);
						outtextxy(60, 470, "进入关卡 1");
						choose1 = 1;
						choose2 = 2;

						
					}
					else if (isMouseOverButton(mouseX, mouseY, 120, 270)) {
						mciSendString("close worldbg.mp3", 0, 0, 0);
						choose1 = 1;
						choose2 = 0;
						outtextxy(60, 470, "进入关卡 2");

					}
					else if (isMouseOverButton(mouseX, mouseY, 120, 340)) {
						choose1 = 0;
						choose2 = 2;
						mciSendString("close worldbg.mp3", 0, 0, 0);
						outtextxy(60, 470, "进入关卡 3");
					}
					else if (isMouseOverButton(mouseX, mouseY, 120, 410)) {
						choose1 = 0;
						choose2 = 0;
						mciSendString("close worldbg.mp3", 0, 0, 0);
						outtextxy(60, 470, "进入关卡 4");
					}


					init();

					updateWindow();

					while (1) {
						userClick();
						check();
						move();
						if (!ismoving) xiaochu();
						huanyuan();
						if (!ismoving)updateGame();
						updateWindow();

						if (ismoving)Sleep(10);

					}

					system("pause");

					Sleep(2000); // Display message for 2 seconds
				}
			}
		}
	}

	closegraph(); // Close graphics window
	return 0;
}
