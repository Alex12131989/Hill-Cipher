#include "software.h"
#include "menu.h"

void pause()
{
	HANDLE wHnd = GetStdHandle(STD_OUTPUT_HANDLE);
	puts("Press any key to continue.......");
	SetConsoleTextAttribute(wHnd, 14 + 14 * 16);
	system("pause");
}