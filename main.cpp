#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string> // 确保引入 string

using namespace std;

bool gameOver;
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100];
int nTail;

enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
Direction dir;

// 双缓冲相关
HANDLE hOut[2];
int activeBuf = 0;
COORD coord = { 0, 0 };
DWORD bytes = 0;

void Setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    nTail = 0; // 必须重置蛇身长度

    // 创建两个缓冲区
    hOut[0] = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
    hOut[1] = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);

    // 设置缓冲区和窗口大小，防止墙体错位
    COORD bufferSize = { (short)(width + 5), (short)(height + 5) };
    SMALL_RECT windowSize = { 0, 0, (short)(width + 4), (short)(height + 4) };
    
    for (int i = 0; i < 2; i++) {
        SetConsoleScreenBufferSize(hOut[i], bufferSize);
        SetConsoleWindowInfo(hOut[i], TRUE, &windowSize);
        // 隐藏光标
        CONSOLE_CURSOR_INFO cci = { 1, FALSE };
        SetConsoleCursorInfo(hOut[i], &cci);
    }
}

void SaveGame() {
    ofstream outFile("save.txt");
    if (outFile.is_open()) {
        outFile << x << " " << y << " " << fruitX << " " << fruitY << " " << score << " " << nTail << " " << (int)dir << endl;
        for (int i = 0; i < nTail; i++) {
            outFile << tailX[i] << " " << tailY[i] << " ";
        }
        outFile.close();
    }
}

void LoadGame() {
    ifstream inFile("save.txt");
    if (inFile.is_open()) {
        int tempDir;
        inFile >> x >> y >> fruitX >> fruitY >> score >> nTail >> tempDir;
        dir = (Direction)tempDir;
        for (int i = 0; i < nTail; i++) {
            inFile >> tailX[i] >> tailY[i];
        }
        inFile.close();
    }
}

void Draw() {
    string frame = "";

    // 构建帧内容
    for (int i = 0; i < width + 2; i++) frame += "#";
    frame += "\n";

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0) frame += "#";

            if (i == y && j == x)
                frame += "O";
            else if (i == fruitY && j == fruitX)
                frame += "F";
            else {
                bool print = false;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        frame += "o";
                        print = true;
                        break;
                    }
                }
                if (!print) frame += " ";
            }
            if (j == width - 1) frame += "#";
        }
        frame += "\n";
    }

    for (int i = 0; i < width + 2; i++) frame += "#";
    frame += "\nScore: " + to_string(score) + " | K:Save L:Load\n";

    // --- 核心修复部分 ---
    // 1. 将光标重置到缓冲区左上角
    SetConsoleCursorPosition(hOut[activeBuf], coord);
    // 2. 使用 WriteConsoleA，它能正确解析 \n
    WriteConsoleA(hOut[activeBuf], frame.c_str(), (DWORD)frame.length(), &bytes, NULL);
    // 3. 切换活跃缓冲区
    SetConsoleActiveScreenBuffer(hOut[activeBuf]);
    activeBuf = !activeBuf;
}

void Input() {
    if (_kbhit()) {
        switch (_getch()) {
            case 'a': if (dir != RIGHT) dir = LEFT;  break;
            case 'd': if (dir != LEFT)  dir = RIGHT; break;
            case 'w': if (dir != DOWN)  dir = UP;    break;
            case 's': if (dir != UP)    dir = DOWN;  break;
            case 'k': SaveGame(); break;
            case 'l': LoadGame(); break;
            case 'x': gameOver = true; break;
        }
    }
}

void Logic() {
    if (dir == STOP) return;

    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default:    break;
    }

    if (x < 0 || x >= width || y < 0 || y >= height) gameOver = true;
    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y) gameOver = true;
    }

    if (x == fruitX && y == fruitY) {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++;
    }
}

int main() {
    srand((unsigned)time(NULL));
    Setup();
    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(80); 
    }
    return 0;
}