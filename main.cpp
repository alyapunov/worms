#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <cstdlib>

// Это функция для очистки экрана. Магия.
void cls()
{
	printf("\033[2J\033[1;1H");
}

// Это функция, которая подготавливает консоль (делает магию), чтобы работала фукнция kbhit (см ниже.)
void kbinit()
{
	struct termios trm;
	tcgetattr(STDIN_FILENO, &trm);
	trm.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &trm);

	int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
	fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}

// Это функция, которая возвращает обратно то, что было сделано в kbinit().
void kbfin()
{
	struct termios trm;
	tcgetattr(STDIN_FILENO, &trm);
	trm.c_lflag |= (ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &trm);

	int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
	fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
}

int kbhit()
{
	int res = ' ';
	for (;;) {
		int ch = getchar();
		if (ch == EOF)
			return res;
		if (ch == 033) {
			// That's a control symbol. Perhaps it's an arrow key.
			getchar(); // Skip second control symbol '['
			res = getchar();
		}
	}
}

void draw(int w, int h, int x[30], int y[30], int len)
{
	//╔ ╝╔ ╝ ╚═ ╗ ║ ═
	for (int i = 0; i < w + 2; i++) {
		printf("#");
	}
	printf("\n");
	for (int i = 0; i < h; i++) {
		printf("#");
		for (int j = 0; j < w; j++) {
			bool was_pr = false;

			if (x[0] == j && y[0] == i) {
				printf("@");
				was_pr = true;
			}
			
			for (int k = 1; k < len; k++) {
				if (x[k] == j && y[k] == i) {
					printf("*");
					was_pr = true;
				}
			}

			if (!was_pr)
				printf(" ");
		}
		printf("#\n");
	}
	for (int i = 0; i < w + 2; i++) {
		printf("#");
	}
	printf("\n");
}

bool move(int w, int h, int x[30], int y[30], int len, int hit)
{
	for (int i = len - 1; i > 0; i--) {
		x[i] = x[i - 1];
		y[i] = y[i - 1];
	}
	if (hit == 'A') {
		y[0] = y[0] - 1;
	}
	if (hit == 'B') {
		y[0] = y[0] + 1;
	}
	if (hit == 'C') {
		x[0] = x[0] + 1;
	}
	if (hit == 'D') {
		x[0] = x[0] - 1;
	}	
	if (x[0] == -1 || x[0] == w || y[0] == -1 || y[0] == h) {
		return false;
	}
	else {
		return true;
	}
}

int main()
{
	kbinit();
	int prev_hit = ' ';
	int x[30];
	int y[30];
	int len = 30;
	for(int i = 0; i < len; i++ ) {
		x[i] = -1;
		y[i] = -1;
	}

	x[0] = 5;
	y[0] = 5;

	int w = 80;
	int h = 30;
	int spt = 125000;
	for (;;) {
		cls();
		draw(w, h, x, y, len);
		usleep(spt);
		int hit = kbhit();
		// hit == ' ' ничего не нажато
		// hit == 'A' нажата стрелка вверх
		// hit == 'B' нажата стрелка вниз
		// hit == 'C' нажата стрелка вправо
		// hit == 'D' нажата стрелка влево
		if (hit == ' ') {
			hit = prev_hit;
		}
		prev_hit = hit;
		if (!move (w, h, x, y, len, hit)) {
			printf("game over :(");
			break;
		}
	}

	kbfin();
}
