#include <iostream>
#include <conio.h>
#include <Windows.h>

bool gameOver;
const int width = 20, height = 20;
int x, y, fruitX, fruitY, score,bScore,nTail,rBonus;
int tailX[100], tailY[100];

enum sDir {
	STOP = 0,
	LEFT,
	RIGHT,
	UP,
	DOWN
};

sDir dir;


void Setup()
{

	gameOver = false;
	dir = STOP;
	x = width / 2;
	y = height / 2;

	std::srand(std::time(nullptr));

	fruitX = std::rand() % width;
	fruitY = std::rand() % height;
	rBonus = (rand() % 8) + 1;


	nTail = 0;
	score = 0;
}

void Draw()
{
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0,0 });

	for (int i = 0; i < width+2; i++)
	{
		std::cout << "#";
	}
	std::cout << "\n";


	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			if (j == 0)
				std::cout << "#";

			if (x == j && y == i)
				std::cout << "O";

			else if (fruitX == j && fruitY == i)
			{
				if (score != 0 && score % 10 == rBonus && bScore != score)
				{
					std::cout << "\033[38;2;255;5;5mI\033[0m";
					
				}
				else
					std::cout << "\033[38;2;255;100;100mi\033[0m";
			}


			else
			{
				bool print = true;
				for (int k = 0; k < nTail; k++)
			        {
			        	if (j == tailX[k] && i == tailY[k])
						{
							std::cout << "o";
							print = false;
						}

			        }

				if (print)
					std::cout << " ";
			}

			if (j == width - 1 )
				std::cout << "#\n";
		}
	}


	for (int i = 0; i < width+2; i++)
	{
		std::cout << "#";
	}
	std::cout << "\n";


	std::cout << "Score: " << score << "\n";
}

void Input()
{
	if (_kbhit())
	{

		switch (_getch())
		{
		case 'a':
		case 'A':
			dir = LEFT;
			break;
		case 'w':
		case 'W':
			dir = UP;
			break;
		case 's':
		case 'S':
			dir = DOWN;
			break;
		case 'd':
		case 'D':
			dir = RIGHT;
			break;
		case 'q':
		case 'Q':
			dir = STOP;
			break;
		case 'x':
		case 'X':
			gameOver = true;
			break;

		}
	}
}

void Logic()
{

	int prevX = tailX[0], prevY = tailY[0];
	int prev2X, prev2Y;
	tailX[0] = x; tailY[0] = y;

	for (int i = 1; i < nTail; i++)
	{
		prev2X = tailX[i];
		prev2Y = tailY[i];
		tailX[i] = prevX;
		tailY[i] = prevY;
		prevX = prev2X;
		prevY = prev2Y;
	}

	if (x == fruitX && y == fruitY)
	{

		if (score != 0 && score % 10 == rBonus && bScore != score)
		{
				score += 10;
				bScore = score;
				fruitX = (rand() % (width - 2)) + 1;
				fruitY = (rand() % (height - 2)) + 1;
				nTail++;
				rBonus = (rand() % 8) + 1;
		}
		else
		{
			score++;
			fruitX = (rand() % (width - 2)) + 1;
			fruitY = (rand() % (height - 2)) + 1;
			nTail++;
		}
	}



	switch (dir)
	{
	case STOP:
		break;
	case LEFT:
		x--;
		break;
	case UP:
		y--;
		break;
	case DOWN:
		y++;
		break;
	case RIGHT:
		x++;
		break;
	}

	// Game ends when you touch the borders
	//if (x > width - 1 || y > height - 1 || x < 0 || y < 0)
	//	gameOver = true;
	

	if (x >= width)
		x = 0;
	else if (x < 0)
		x = width - 1;

	if (y >= height)
		y = 0;
	else if (y < 0)
		y = height - 1;

	for (int i = 0; i < nTail; i++)
	{
		if (x == tailX[i] && y == tailY[i])
			gameOver = true;
	}
}
int main()
{

	Setup();
	while (!gameOver)
	{
		Draw();
		Input();
		Logic();
		Sleep(60);

	}
}

