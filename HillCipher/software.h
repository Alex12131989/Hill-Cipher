#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define HILL 26
#define MAX_CHAR_COUNT 1989

struct Matrix {
	int** matrix;
	int size;
};

int findDet(int** matrix, int size);
int modular_inverse(int det);

int default_hill2_matrix[2][2];
int default_hill3_matrix[3][3];
int default_hill4_matrix[4][4];


void intInput(int* number, int domain_type);
void stringInput(char* string);

void matrixInput(int** matrix, int size);

char* encode(char string[], int** matrix, int matrix_size);
char* decode(char string[], int** matrix, int matrix_size, int det);
void cache(char* message);
void pause();