// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include <windows.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>




char field[10][10];
char shots[10][10];

void matrx()
{
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			field[i][j] = '.';
		}
	}
}

void matrx2()
{
	for (int i = 0; i < 10; i++) {
		for (int j = 0; j < 10; j++) {
			shots[i][j] = '.';
		}
	}
}


int parseCell(const char* s, int* x, int* y)
{
	char l = tolower((unsigned char)s[0]);
	if (l < 'a' || l > 'j') return 0;

	char* end;
	long v = strtol(s + 1, &end, 10);
	if (end == s + 1 || v < 1 || v > 10) return 0;

	*x = (int)v;          // столбец (число)
	*y = l - 'a' + 1;     // строка: a=1, b=2, …
	return 1;
}


void showBoth()
{
	const char* letters = "ABCDEFGHIJ";
	printf("        ВАШЕ ПОЛЕ                       ВАШИ ВЫСТРЕЛЫ\n\n");

	printf("   ");
	for (int j = 0; j < 10; j++) printf("%2с", letters[j]);
	printf("                ");
	for (int j = 0; j < 10; j++) printf("%2c", letters[j]);
	printf("\n");

	printf("\033[31m  +\033[0m");
	for (int j = 0; j < 10; j++) printf("\033[31m--\033[0m");
	printf("\033[31m+           +\033[0m");
	for (int j = 0; j < 10; j++) printf("\033[31m--\033[0m");
	printf("\033[31m+\n\033[0m");

	for (int i = 0; i < 10; i++) {
		printf("%2d\033[31m|\033[0m", i + 1);
		for (int j = 0; j < 10; j++) printf("%c ", field[i][j]);
		printf("\033[31m|         \033[0m");
		printf("%2d\033[31m|\033[0m", i + 1);
		for (int j = 0; j < 10; j++) printf("%c ", shots[i][j]);
		printf("\033[31m|\033[0m\n");
	}

	printf("\033[31m  +\033[0m");
	for (int j = 0; j < 10; j++) printf("\033[31m--\033[0m");
	printf("\033[31m+           +\033[0m");
	for (int j = 0; j < 10; j++) printf("\033[31m--\033[0m");
	printf("\033[31m+\n\033[0m");
}



void placeShip()
{
	int ships[] = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };
	for (int s = 0; s < 10; s++) {
		showBoth();
		int x, y, dir;
		// Цикл проверки: пока координаты кривые, просим ввести заново
		while (1) {
			printf("\nКораблик размером %d. Введите x, y и направление (1-горизонт, 2-вертик): ", ships[s]);
			scanf_s("%d %d %d", &x, &y, &dir);

			// Ограничение 1: направление 1 или 2, координаты от 1 до 10
			if (dir < 1 || dir > 2 || x < 1 || x > 10 || y < 1 || y > 10) {
				printf("Ошибка: координаты 1-10, направление 1 или 2.\n");
				continue; // Начать цикл заново
			}

			// Ограничение 2: не вылезает ли за край
			if ((dir == 1 && x + ships[s] - 1 > 10) || (dir == 2 && y + ships[s] - 1 > 10)) {
				printf("Ошибка: Корабль не помещается на поле!\n");
				continue;
			}

			// Ограничение 3: не занято ли место (проверяем, что там точки '.')
			int free = 1;
			for (int k = 0; k < ships[s]; k++) {
				int cx = (dir == 1) ? x - 1 + k : x - 1;
				int cy = (dir == 1) ? y - 1 : y - 1 + k;
				if (field[cy][cx] != '.') { free = 0; break; }
			}
			if (!free) {
				printf("Ошибка: Здесь уже есть корабль!\n");
				continue;
			}
			break; // Если дошли сюда — все проверки пройдены, выходим из while
		}

		// Ставим корабль (код выполнится только если все проверки пройдены)
		for (int k = 0; k < ships[s]; k++) {
			if (dir == 1) field[y - 1][x - 1 + k] = '#';
			else          field[y - 1 + k][x - 1] = '#';
		}
		system("cls");
	}
}



void play()
{
	while (1) {
		showBoth();

		int x, y;
		printf("\nВыстрел (x y, 0 0 - выход): ");
		if (scanf_s("%d %d", &x, &y) != 2) {
			while (getchar() != '\n');
			printf("Ошибка ввода.\n");
			continue;
		}

		if (x == 0 && y == 0) return;

		if (x < 1 || x > 10 || y < 1 || y > 10) {
			printf("Мимо поля!\n");
			while (getchar() != '\n'); getchar();
			continue;
		}

		int cx = x - 1, cy = y - 1;

		if (shots[cy][cx] != '.') {
			printf("Сюда уже стреляли!\n");
			while (getchar() != '\n'); getchar();
			continue;
		}

		int res;
		printf("Результат (1 - попал, 2 - мимо): ");
		if (scanf_s("%d", &res) != 1 || (res != 1 && res != 2)) {
			while (getchar() != '\n');
			printf("Нужно 1 или 2.\n");
			continue;
		}

		shots[cy][cx] = (res == 1) ? 'X' : 'o';
		while (getchar() != '\n');
	}
}


int main(void)
{


	system("chcp 1251 > nul");

	matrx();
	matrx2();
	placeShip();
	play();


	return 0;


}
