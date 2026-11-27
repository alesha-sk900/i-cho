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
	if (s[0] == '\0') return 0;

	char l = (char)tolower((unsigned char)s[0]);

	// tolower не знает русских букв — заглавные «А..Я» переводим в строчные вручную
	if (l >= (char)0xC0 && l <= (char)0xDF) l += 0x20;

	const char* rows = "абвгдежзик";   // русская строка столбцов
	const char* lat = "abcdefghij";   // латиница тоже работает

	int idx = -1;
	for (int i = 0; i < 10; i++) {
		if (l == rows[i] || l == lat[i]) { idx = i; break; }
	}
	if (idx < 0) return 0;

	char* end;
	long v = strtol(s + 1, &end, 10);
	if (end == s + 1 || v < 1 || v > 10) return 0;

	*y = (int)v;      // столбец (число)
	*x = idx + 1;     // строка: а=1, б=2, …
	return 1;
}



void showBoth()
{
	const char* letters = "АБВГДЕЖЗИК";
	printf("        ВАШЕ ПОЛЕ                       ВАШИ ВЫСТРЕЛЫ\n\n");

	printf("  ");
	for (int j = 0; j < 10; j++) printf("%2c", letters[j]);
	printf("             ");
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
		// Цикл проверки: пока ввод кривой, просим заново
		while (1) {
			char cell[16];
			printf("\nКораблик размером %d. Введите клетку (например, a5) и направление (1-горизонт, 2-вертик): ", ships[s]);

			if (scanf_s("%15s", cell, (unsigned)sizeof(cell)) != 1) {
				while (getchar() != '\n');
				printf("Ошибка ввода.\n");
				continue;
			}

			if (!parseCell(cell, &x, &y)) {
				while (getchar() != '\n');
				printf("Ошибка: клетка вида a1..j10.\n");
				continue;
			}

			if (scanf_s("%d", &dir) != 1 || dir < 1 || dir > 2) {
				while (getchar() != '\n');
				printf("Ошибка: направление 1 или 2.\n");
				continue;
			}

			// Ограничение 2: не вылезает ли за край
			if ((dir == 1 && x + ships[s] - 1 > 10) || (dir == 2 && y + ships[s] - 1 > 10)) {
				printf("Ошибка: Корабль не помещается на поле!\n");
				while (getchar() != '\n');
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
				while (getchar() != '\n');
				continue;
			}

			while (getchar() != '\n'); // съесть остаток строки
			break; // Все проверки пройдены — выходим из while
		}

		// Ставим корабль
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
		system("cls");
		showBoth();

		char cell[16];
		int x, y;

		// ---------- МЕНЮ ----------
		int choice;
		printf("\n1 - Ваш ход (стреляем)\n");
		printf("2 - Ход противника (отмечаем его выстрел)\n");
		printf("q - Выход\n");
		printf("Выберите: ");

		if (scanf_s("%d", &choice) != 1) {
			while (getchar() != '\n');
			printf("Ошибка: введите 1 или 2.\n");
			system("pause");
			continue;
		}
		while (getchar() != '\n');

		// ---------- 1: МОЙ ВЫСТРЕЛ ----------
		if (choice == 1) {
			printf("\nМой выстрел (клетка, например b7): ");
			if (scanf_s("%15s", cell, (unsigned)sizeof(cell)) != 1) {
				while (getchar() != '\n');
				printf("Ошибка ввода.\n");
				continue;
			}
			while (getchar() != '\n');

			if (cell[0] == 'q' || cell[0] == 'Q') return;

			if (!parseCell(cell, &x, &y)) {
				printf("Ошибка: клетка вида a1..j10.\n");
				continue;
			}

			int cx = x - 1, cy = y - 1;

			if (shots[cy][cx] != '.') {
				printf("Сюда уже стреляли!\n");
				continue;
			}

			int res;
			printf("Результат противника (1 - попал, 2 - мимо): ");
			if (scanf_s("%d", &res) != 1 || (res != 1 && res != 2)) {
				while (getchar() != '\n');
				printf("Нужно 1 или 2.\n");
				continue;
			}
			while (getchar() != '\n');

			shots[cy][cx] = (res == 1) ? 'X' : 'o';
		}

		// ---------- 2: ВЫСТРЕЛ ПРОТИВНИКА ----------
		else if (choice == 2) {
			while (1) {
				printf("\nПротивник стрелял в клетку (например b7, q - в меню): ");
				if (scanf_s("%15s", cell, (unsigned)sizeof(cell)) != 1) {
					while (getchar() != '\n');
					printf("Ошибка ввода.\n");
					continue;
				}
				while (getchar() != '\n');

				if (cell[0] == 'q' || cell[0] == 'Q') break;

				if (!parseCell(cell, &x, &y)) {
					printf("Ошибка: клетка вида a1..j10.\n");
					continue;
				}

				int cx = x - 1, cy = y - 1;

				if (field[cy][cx] == 'X' || field[cy][cx] == 'o') {
					printf("Туда уже стреляли! Введите другую клетку.\n");
					continue;
				}

				if (field[cy][cx] == '#') {
					printf("ПОПАДАНИЕ по нашему кораблю!\n");
					field[cy][cx] = 'X';
				}
				else {
					printf("Мимо.\n");
					field[cy][cx] = 'o';
				}
				break;
			}
		}

		// ---------- НЕВЕРНЫЙ ПУНКТ ----------
		else {
			printf("Нет такого пункта меню.\n");
		}
	}
}


int main(void)
{

	SetConsoleOutputCP(65001);

	system("chcp 1251 > nul");

	matrx();
	matrx2();
	placeShip();
	play();


	return 0;


}
