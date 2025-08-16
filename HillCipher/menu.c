#include "menu.h"
#include "software.h"

void cursorVisibility(int visible, HANDLE handle) {
	CONSOLE_CURSOR_INFO ccInfo;
	ccInfo.bVisible = visible;
	ccInfo.dwSize = 20;
	SetConsoleCursorInfo(handle, &ccInfo);
}

void showOptions(int row_number, char* text, HANDLE handle, WORD color) {
	COORD cursorPosition = { 60, row_number*2 };
	SetConsoleTextAttribute(handle, color);
	SetConsoleCursorPosition(handle, cursorPosition);
	printf("%s", text);
}

void optionsDefault(int row, char* text, HANDLE handle) {
	showOptions(row, text, handle, 1+14*16);
}
void chosenOption(int row, char* text, HANDLE handle) {
	showOptions(row, text, handle, 2+14*16);
}
void inactiveOption(int row, char* text, HANDLE handle) {
	showOptions(row, text, handle, 8 + 14 * 16);
}

void selectOption(int* activeItem, struct Navigation* items, int itemCount, HANDLE handle, int inactive_index) {
	int iKey = 67;
	while (iKey != ENTER) {
		if (_kbhit()) {
			iKey = _getch();
			switch (iKey) {
			case KEY_ARROW_UP:
				if (*activeItem > 0) {
					optionsDefault(*activeItem + 5, items[*activeItem].text, handle);
					if (*activeItem == inactive_index + 1)
						(*activeItem) -= 2;
					else
						(*activeItem)--;
					chosenOption(*activeItem + 5, items[*activeItem].text, handle);

				}
				break;
			case KEY_ARROW_DOWN:
				if (*activeItem < itemCount - 1) {
					optionsDefault(*activeItem + 5, items[*activeItem].text, handle);
					if (*activeItem == inactive_index - 1)
						(*activeItem) += 2;
					else
						(*activeItem)++;
					chosenOption(*activeItem + 5, items[*activeItem].text, handle);
				}
				break;
			}
		}

	}
}

void menu(struct Navigation* items, int itemCount, int extra_text, int inactive_index) {
	int activeItem = 0;
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(wHnd, 14 * 16); //background orange
	int run = 1;
	while (run) {
		system("cls");
		if (extra_text == 1) {
			COORD pos;
			pos.X = 50;
			pos.Y = 8;
			SetConsoleCursorPosition(wHnd, pos);
			SetConsoleTextAttribute(wHnd, 5 + 14 * 16); //purple text on orange background
			printf("CHOOSE SIZE OF THE MATRIX");
		}
		cursorVisibility(0, wHnd);
		for (int i = 0; i < itemCount; i++) {
			if (i == inactive_index - 1)
				inactiveOption(i + 5, items[i].text, wHnd);
			else
				optionsDefault(i + 5, items[i].text, wHnd);
		}
		chosenOption(activeItem + 5, items[activeItem].text, wHnd);
		selectOption(&activeItem, items, itemCount, wHnd, inactive_index - 1);
		cursorVisibility(1, wHnd);
		items[activeItem].function();
		if (items[activeItem].exit) {
			SetConsoleTextAttribute(wHnd, 14+14*16); //invisible text
			run = 0;
		}
	}
}