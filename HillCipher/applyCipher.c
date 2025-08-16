#include "software.h"

int default_hill2_matrix[2][2] = { {1, 0}, {2, 3} };								//det = 3,      modular inverse = 9
int default_hill3_matrix[3][3] = { {1, 3, 0}, {1, 4, 6}, {3, 2, 1} };				//det = 43(17),     modular inverse = 23
int default_hill4_matrix[4][4] = { {4,3,7,2}, {3,0,9,8}, {6,4,2,1}, {2,8,1,3} };	//det = 1487(5), modular inverse = 21
char alphabet[HILL] = { 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z' };
char c_alphabet[HILL] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z' };

void getMinor(int** minor, int** matrix, int size, int row, int col) {
	int i1 = 0;
	for (int i = 0; i < size; i++) {
		if (i != row) {
			int j1 = 0;
			for (int j = 0; j < size; j++) {
				if (j != col) {
					minor[i1][j1] = matrix[i][j];
					j1++;
				}
			}
			i1++;
		}
	}
}

int findDet(int** matrix, int size) {
	int det = 0, minor_det;
	int** minor = malloc(sizeof(int*) * (size - 1));
	for (int i = 0; i < size - 1; i++)
		minor[i] = malloc(sizeof(int) * (size - 1));
	if (size == 2) 
		det = matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
	else
		for (int j = 0; j < size; j++) {
			getMinor(minor, matrix, size, 0, j);
			minor_det = findDet(minor, size-1);
			det += pow(-1, 2 + j) * matrix[0][j] * minor_det;
		}
	free(minor);
	return det;
}

void Mod(int* number) {
	int modulo = *number % HILL;
	if (modulo < 0) 
		modulo += HILL;
	*number = modulo;
}

int modular_inverse(int number) {
	int multiplier = 1, valid = 1;
	int prime_divisors[2] = { 2, 13 };
	Mod(&number);
	for (int i = 0; i < sizeof(prime_divisors) / sizeof(int); i++) {
		if (number % prime_divisors[i] == 0) {
			valid = 0;
			multiplier = -1;
		}
	}

	while (number * multiplier % HILL != 1 && valid)
		multiplier++;

	return multiplier;
} 

void matrixAdjoint(int** adjoint, int** matrix, int size, int mod_inverse) {
	//adjoint itself
	int minor_det;
	int** minor = malloc(sizeof(int*) * (size - 1));
	for (int i = 0; i< size -1; i++)
		minor[i] = malloc(sizeof(int) * (size - 1));
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			getMinor(minor, matrix, size, i, j);
			if (size == 4)
				minor_det = findDet(minor, 3);
			else if (size == 3)
				minor_det = findDet(minor, 2);
			else if (size == 2)
				minor_det = minor[0][0];
			if ((i + j) % 2 == 1)
				minor_det *= -1;
			adjoint[j][i] = minor_det;
		}
	}
	//modular inverse
	for (int i = 0; i < size; i++) 
		for (int j = 0; j < size; j++) {
			adjoint[i][j] *= mod_inverse;
			Mod(&adjoint[i][j]);
		}
	free(minor);
}

void charToInt(int** vectors, char text[MAX_CHAR_COUNT], int* size, int matrix_size) {
	for (int i = 0; i < strlen(text); i++) {
		//common punctiation marks and space (fool proof)
		if (text[i] == ' ' || text[i] == ',' || text[i] == '.' || text[i] == '-' || text[i] == ':' || text[i] == ';' 
			|| text[i] == '\"' || text[i] == '\'' || text[i] == '[' || text[i] == ']' || text[i] == '(' || text[i] == ')') {
			for (int j = i; j < strlen(text); j++) {
				text[j] = text[j + 1];
			}
			i--;
		}
	}
	//convertion of character into numbers)
	int* num_array = malloc(sizeof(int) * (strlen(text)+matrix_size));
	for (int i = 0; i < strlen(text); i++) {
		for (int j = 0; j < HILL; j++) {
			if (text[i] == alphabet[j] || text[i] == c_alphabet[j]) {
				num_array[i] = j;
				j = HILL;
			}
			else if (j == HILL - 1)
			{
				printf("Message contained some unwonted signs\n");
				pause();
				exit(1);
			}
		}
	}
	int to_mod_zero = matrix_size - strlen(text) % matrix_size;
	if (to_mod_zero == matrix_size)
		to_mod_zero = 0;
	if (to_mod_zero != 0)
		for (int i = 0; i < to_mod_zero; i++)
			num_array[strlen(text) + i] = 25;		//rarely used 'z'


	for (int i = 0, k = 0; i < (strlen(text) + to_mod_zero) / matrix_size; i++) {
		for (int j = 0; j < matrix_size; j++) {
			vectors[i][j] = num_array[k];
			k++;
		}
	}

	*size = strlen(text) + to_mod_zero;
	free(num_array);
}

void vectTimesMatrix(int** productArray, int** vectors, int** matrix, int size, int textsize) {
	//initialize each element to get sum
	for (int i = 0; i < textsize / size; i++)
		for (int j = 0; j < size; j++)
			productArray[i][j] = 0;

	for (int h = 0; h < textsize / size; h++) 
		for (int i = 0; i < size; i++) 
			for (int j = 0; j < size; j++) {
				productArray[h][i] += matrix[i][j] * vectors[h][j];
			}

	for (int i = 0; i < textsize / size; i++)
		for (int j = 0; j < size; j++)
			Mod(&productArray[i][j]);
}

char* intToLetter(int** ints, int size, int textsize) {
	char* inscripted = malloc(sizeof(char) * textsize);
	int h = 0;
	//this looks terrifing, but all it does is converts numbers from ints into letters and adds them into inscripted array
	for (int i = 0; i < textsize/size; i++)
		for (int j = 0; j < size; j++)
			for (int k = 0; k < HILL; k++)
				if (ints[i][j] == k) {
					inscripted[h] = alphabet[k];
					k = HILL;
					h++;
				}
	inscripted[h] = '\0';	//if i don't assign it, the program displays extra gibberish, like stars and second powers, and its size increases
	return inscripted;
}

char* encode(char string[], int** matrix, int matrix_size) {
	int size = strlen(string);
	int** vectors = malloc(sizeof(int*) * (size + matrix_size) / matrix_size);
	for (int i = 0; i < (size + matrix_size) / matrix_size; i++)
		vectors[i] = malloc(sizeof(int) * matrix_size);
	charToInt(vectors, string, &size, matrix_size);

	int** productArray = malloc(sizeof(int*) * size / matrix_size);
	for (int i = 0; i < size / matrix_size; i++)
		productArray[i] = malloc(sizeof(int) * matrix_size);

	vectTimesMatrix(productArray, vectors, matrix, matrix_size, size);

	char* temp_string = malloc(sizeof(char) * size);
	temp_string = intToLetter(productArray, matrix_size, size);
	return temp_string;
}

char* decode(char string[], int** matrix, int matrix_size, int mod_inverse) {
	int size = strlen(string);
	int** vectors = malloc(sizeof(int*) * (size + matrix_size) / matrix_size);
	for (int i = 0; i < (size + matrix_size) / matrix_size; i++)
		vectors[i] = malloc(sizeof(int) * matrix_size);
	charToInt(vectors, string, &size, matrix_size);

	int** adjoint = malloc(sizeof(int*) * matrix_size);
	for (int i = 0; i < matrix_size; i++)
		adjoint[i] = malloc(sizeof(int) * matrix_size);

	if (mod_inverse == -1)
		return 0;
	else {
		matrixAdjoint(adjoint, matrix, matrix_size, mod_inverse);

		int** productArray = malloc(sizeof(int*) * size / matrix_size);
		for (int i = 0; i < size / matrix_size; i++)
			productArray[i] = malloc(sizeof(int) * matrix_size);

		vectTimesMatrix(productArray, vectors, adjoint, matrix_size, size);

		char* temp_string = malloc(sizeof(char) * size);
		temp_string = intToLetter(productArray, matrix_size, size);
		return temp_string;
	}
}

void cache(char* message) {
	int valid = 0;
	char* encrypt_again = malloc(sizeof(char) * MAX_CHAR_COUNT);
	if (!strlen(message)) {
		printf("Enter your message here: ");
		stringInput(message);
	}
	else {
		printf("Do you want to decode last encoded message: \n\"%s\"? ", message);
		int not_first_time = 0;
		while (!valid) {
			//this way we can check each strcmp separately and based on that give our answer (True/False)
			if (!strcmp(encrypt_again, "yes"))
				valid = 1;
			else if (!strcmp(encrypt_again, "YES"))
				valid = 1;
			else if (!strcmp(encrypt_again, "no"))
				valid = 1;
			else if (!strcmp(encrypt_again, "NO"))
				valid = 1;
			else {
				if (not_first_time)
					printf("Please reenter yes or no: ");
				else
					not_first_time = 1;
				stringInput(encrypt_again);			//YES OR NO
			}
		}
		if (!strcmp(encrypt_again, "yes") || !strcmp(encrypt_again, "YES"))
			printf("");			//skip AKA my equivalent of continue without the loop
		else if (!strcmp(encrypt_again, "no") || !strcmp(encrypt_again, "NO")) {
			printf("\nOk, enter your message here then: ");
			stringInput(message);		//input new string 
		}
	}
	free(encrypt_again);
}