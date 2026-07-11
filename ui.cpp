
#include "ui.h"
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
	playBackground();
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