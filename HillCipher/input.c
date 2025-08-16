#include "software.h"

void intInput(int* number, int domain_type) {
	int valid = 0, first_time = 1;
	while (!valid) {
		if (!first_time) {
			printf("Reenter the number: ");
		}
		valid = scanf_s("%d", number);
		while (getchar() != '\n');
		if (domain_type == 1)
			if (*number < 1)
				valid = 0;
			else
				continue;
		else if (domain_type == 2)
			if (*number < 1 || *number > 3)
				valid = 0;
		first_time = 0;
	}
}

void stringInput(char* string) {
	fgets(string, MAX_CHAR_COUNT, stdin);
	string[strlen(string) - 1] = '\0';
}

void matrixInput(int** matrix, int size) {
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			intInput(&matrix[i][j], 0);
		}
	}
}

