#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>  

using namespace std;
#define ROWS 25
#define COLS 82

class head {
private:
	char shape;
	int x;
	int y;
public:
	head(char shape, char x, char y) {
		this->shape = shape;
		this->x = x;
		this->y = y;
	}

	head() {
		x = 0;
		y = 0;
		shape = 'O';
	}

	int getx() {
		return this->x;
	}
	int gety() {
		return this->y;
	}

	void generateHead(char canvas[ROWS][COLS]) {
		x = rand() % COLS;
		y = rand() % ROWS;

		canvas[y][x] = shape;

	}

	void moveLeft(char canvas[ROWS][COLS]) {
		canvas[y][x] = ' ';
		if (x > 0)
		{
			x--;
		}
		else {
			x = COLS - 1;
		}
		canvas[y][x] = shape;
	}
	void moveRight(char canvas[ROWS][COLS]) {
		canvas[y][x] = ' ';
		if (x < COLS - 1)
		{
			x++;
		}
		else {
			x = 0;
		}
		canvas[y][x] = shape;
	}
	void moveDown(char canvas[ROWS][COLS]) {
		canvas[y][x] = ' ';
		if (y < ROWS - 1)
		{
			y++;
		}
		else {
			y = 0;
		}
		canvas[y][x] = shape;
	}
	void moveUp(char canvas[ROWS][COLS]) {
		canvas[y][x] = ' ';
		if (y > 0)
		{
			y--;
		}
		else {
			y = ROWS - 1;
		}
		canvas[y][x] = shape;
	}


};

class food {
private:
	int x;
	int y;
	char shape;
public:
	food(int x, int y, char shape) {
		this->x = x;
		this->y = y;
		this->shape = shape;
	}

	food() {
		x = 0;
		y = 0;
		shape = 'E';
	}

	int getx() {
		return this->x;
	}
	int gety() {
		return this->y;
	}

	void generateFood(char canvas[ROWS][COLS]) {
		x = rand() % COLS;
		y = rand() % ROWS;

		canvas[y][x] = shape;

	}
};
void initiateCanvas(char canvas[ROWS][COLS]) {
	for (int rows = 0; rows < ROWS; rows++)
	{
		for (int cols = 0; cols < COLS; cols++)
		{
			canvas[rows][cols] = ' ';
		}
	}
}

void drawCanvas(char canvas[ROWS][COLS]) {
	for (int i = 0; i < COLS + 2; i++) cout << "=";
	cout << endl;
	for (int rows = 0; rows < ROWS; rows++)
	{
		cout << "=";
		for (int cols = 0; cols < COLS; cols++)
		{
			cout << canvas[rows][cols];
		}
		cout << "=";
		cout << endl;
	}
	for (int i = 0; i < COLS + 2; i++) cout << "=";
}

int main()
{
	srand(time(0));

	char canvas[ROWS][COLS];
	initiateCanvas(canvas);


	int randomX = rand() % COLS;
	int randomY = rand() % ROWS;
	head h;
	h.generateHead(canvas);

	food f;
	f.generateFood(canvas);

	bool right = false;
	bool left = false;
	bool up = false;
	bool down = false;

	int score = 0;

	while (true)
	{
		if (_kbhit()) {
			char choice = _getch();

			if (choice == '0') break;

			up = down = left = right = false;

			if (choice == 'a') left = true;
			else if (choice == 'd') right = true;
			else if (choice == 's') down = true;
			else if (choice == 'w') up = true;
		}

		if (right) h.moveRight(canvas);
		if (left) h.moveLeft(canvas);
		if (up) h.moveUp(canvas);
		if (down) h.moveDown(canvas);

		if (h.getx() == f.getx() && h.gety() == f.gety())//if food eaten up
		{
			score++;
			f.generateFood(canvas);
		}

		system("cls");
		drawCanvas(canvas);
		cout << endl << "Score: " << score;
		Sleep(10);
	}
}