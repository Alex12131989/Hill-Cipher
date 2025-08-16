#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <Windows.h>
#include "software.h"


#define MENU_ITEM_COUNT1 4
#define MENU_ITEM_COUNT2 3
#define KEY_ARROW_UP 72
#define KEY_ARROW_LEFT 75
#define KEY_ARROW_RIGHT 77
#define KEY_ARROW_DOWN 80
#define ENTER 13
#define ESC 27

typedef void (*Handler)();

struct Navigation {
	char* text;
	Handler function;
	int exit;
};

void menu(struct Navigation* items, int itemCount, int extra_text, int inactive_index);