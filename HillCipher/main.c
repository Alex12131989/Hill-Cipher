#include "menu.h"
#include "software.h"
int matrix2[2][2], matrix3[3][3], matrix4[4][4], size, det, option;
int null;
char message[MAX_CHAR_COUNT], encoded[MAX_CHAR_COUNT];

void Quit() 
{

};

int WriteToExternalFile(char* text1, char* text2)
{
	system("cls");
	FILE* ext_txt = fopen("../External Files/encoded message.txt", "a");
	if (ext_txt == NULL)
	{
		puts("Couldn't open the file");
		return 1;
	}

	fprintf(ext_txt, "Input:\n%s\n\nOutput:\n%s\n\n", text1, text2);
	fclose(ext_txt);
	printf("Message has been saved to the \"encoded message.txt\"\n");
	pause();
	return 0;
}

void Encrypt() 
{
	system("cls");
	//for (int i = 0; i < strlen(encoded); i++) ACTUALLY, STRLEN RECALCULATES EVERY ITERATION, MEANING IT WILL CHANGE ONLY THE LAST INDEX
	//	encoded[i] = '\0';	//in case a shorter message entered, it can rewrite \0, and haven't removed data will reapear
	for (int i = strlen(encoded); i >= 0; i--)
		encoded[i] = '\0';
	int** matrix = malloc(sizeof(int*) * size);
	for (int i = 0; i < size; i++)
		matrix[i] = malloc(sizeof(int) * size);
	cache(&message);
	char* temp_string = malloc(sizeof(char) * (strlen(message) + size));
	for (int i = 0; i < size; i++)
		for (int j = 0; j < size; j++)
			if (size == 2)
				matrix[i][j] = matrix2[i][j];
			else if (size == 3)
				matrix[i][j] = matrix3[i][j];
			else if (size == 4)
				matrix[i][j] = matrix4[i][j];
	temp_string = encode(message, matrix, size);
	for (int i = 0; i < strlen(temp_string); i++) {
		encoded[i] = temp_string[i];

	}
	printf("\nEncoded message: \n%s\n\n", encoded);

	char* answer = malloc(sizeof(char) * 13); 
	int valid = 0;
	printf("Do you want to save it into a different file (yes/no)?: ");
	while (!valid)
	{
		valid = scanf("%s", answer);
		while (getchar() != '\n');
		for (int i = 0; i < strlen(answer); i++)
			answer[i] = tolower(answer[i]);
		if (!strcmp(answer, "yes"))
			WriteToExternalFile(&message, &encoded);
		else if (!strcmp(answer, "no"))
			pause();
		else
		{ 
			valid = 0;
			printf("Wrong answer! Reenter yes or no: ");
		}	
	}
};

void Decrypt() 
{
	system("cls");
	for (int i = strlen(message), j = 0; i >= 0; i--, j++)
		message[i] = '\0';
	int** matrix = malloc(sizeof(int*) * size);
	for (int i = 0; i < size; i++)
		matrix[i] = malloc(sizeof(int) * size);
	//encrypt last entered message
	cache(&encoded);
	char* temp_string = malloc(sizeof(char) * (strlen(message) + size));
	for (int i = 0; i < size; i++)
		for (int j = 0; j < size; j++)
			if (size == 2)
				matrix[i][j] = matrix2[i][j];
			else if (size == 3)
				matrix[i][j] = matrix3[i][j];
			else if (size == 4)
				matrix[i][j] = matrix4[i][j];

	temp_string = decode(encoded, matrix, size, det);
	for (int i = 0; i < strlen(temp_string); i++) {
		message[i] = temp_string[i];

	}
	printf("\Decoded message: %s\n\n", message);
	
	char* answer = malloc(sizeof(char) * 13);
	int valid = 0;
	printf("Do you want to save it into a different file (yes/no)?: ");
	while (!valid)
	{
		valid = scanf("%s", answer);
		while (getchar() != '\n');
		for (int i = 0; i < strlen(answer); i++)
			answer[i] = tolower(answer[i]);
		if (!strcmp(answer, "yes"))
			WriteToExternalFile(&message, &encoded);
		else if (!strcmp(answer, "no"))
			pause();
		else
		{
			valid = 0;
			printf("Wrong answer! Reenter yes or no: ");
		}
	}
};

struct Navigation applyCipher[MENU_ITEM_COUNT2] = 
{
	"ENCRYPTION", Encrypt, 0,
	"DECRYPTION", Decrypt, 0,
	"BACK", Quit, 1
};

void FromFile()
{
	int valid = 0, chars_in_line = 100;
	char* file_path = malloc(sizeof(char) * 89), *text = malloc(sizeof(char)*MAX_CHAR_COUNT), *buffer = malloc(sizeof(char)*chars_in_line);
	FILE* file;
	strcpy(file_path, "");
	system("cls");
	printf("Enter full adress of the file: ");
	while (!valid)
	{
		valid = scanf("%[^\n]s", file_path);
		while (getchar() != '\n');
		file = fopen(file_path, "r");
		if ((strstr(file_path, ".txt") != NULL || strstr(file_path, ".bin") != NULL) && file != NULL)
			printf("");
		else
		{
			valid = 0;
			printf("Wrong path! Reenter valid one: ");
		}
	}
	
	strcpy(text, "");
	while (fgets(buffer, chars_in_line, file) != NULL)
	{
		if (buffer[strlen(buffer) - 1] == '\n')
			buffer[strlen(buffer) - 1] = '\0';
		strcat(text, buffer);
		strcat(text, "  ");
	}
	
	for (int i = 0; i < strlen(text); i++)
		message[i] = text[i];

	printf("Text pulled from the file:\n%s\n", message);

	fclose(file);
	free(file_path);
	free(text);
	free(buffer);
	pause();
	if (det < 0)
		menu(applyCipher, MENU_ITEM_COUNT2, 0, 2);
	else
		menu(applyCipher, MENU_ITEM_COUNT2, 0, 0);
}

char* EnterString()
{
	//encode/decode function will prompt to enter string if it's null, which it's currently is
	if (det < 0)
		menu(applyCipher, MENU_ITEM_COUNT2, 0, 2);
	else
		menu(applyCipher, MENU_ITEM_COUNT2, 0, 0);
}

struct Navigation inOutOfApp[MENU_ITEM_COUNT2] =
{
	"FROM EXTERNAL FILE", FromFile, 0,
	"IN-APP ENTER", EnterString, 0,
	"GO BACK", Quit, 1
};

void DefMatrix() 
{
	for (int i = strlen(encoded), j = 0; i >= 0; i--, j++)
		encoded[i] = '\0';
	for (int i = strlen(message), j = 0; i >= 0; i--, j++)
		message[i] = '\0';
	int** matrix = malloc(sizeof(int*) * size);
	for (int i = 0; i < size; i++)
		matrix[i] = malloc(sizeof(int) * size);
	for (int i = 0; i < size; i++)
		for (int j = 0; j < size; j++)
			if (size == 2) {
				matrix[i][j] = default_hill2_matrix[i][j];
				matrix2[i][j] = default_hill2_matrix[i][j];
			}
			else if (size == 3) {
				matrix[i][j] = default_hill3_matrix[i][j];
				matrix3[i][j] = default_hill3_matrix[i][j];
			}
			else if (size == 4) {
				matrix[i][j] = default_hill4_matrix[i][j];
				matrix4[i][j] = default_hill4_matrix[i][j];
			}
	det = findDet(matrix, size);
	det = modular_inverse(det);
	menu(inOutOfApp, MENU_ITEM_COUNT2, 0, 0);
}

void EnterMatrix() 
{
	for (int i = strlen(encoded), j = 0; i >= 0; i--, j++)
		encoded[i] = '\0';
	for (int i = strlen(message), j = 0; i >= 0; i--, j++)
		message[i] = '\0';

	system("cls");	
	int** matrix = malloc(sizeof(int*) * size);
	for (int i = 0; i < size; i++)
		matrix[i] = malloc(sizeof(int) * size);
	printf("Enter your matrix (from left to right row by row):\n");
	matrixInput(matrix, size);
	det = findDet(matrix, size);
	det = modular_inverse(det);
	if (det == -1) {
		printf("\nWith this matrix you won't be able to decrypt stings\nDo you want to:\n1.Use default instead\n\
2.Reenter the matrix\n3.Proceed\n");
		intInput(&option, 2);
	}
	if (option == 1) {
		option = 0;
		DefMatrix();
	}
	else if (option == 2) {
		option = 0;
		EnterMatrix();
	}
	else {
		for (int i = 0; i < size; i++)
			for (int j = 0; j < size; j++)
				if (size == 2)
					matrix2[i][j] = matrix[i][j];
				else if (size == 3)
					matrix3[i][j] = matrix[i][j];
				else if (size == 4)
					matrix4[i][j] = matrix[i][j];
		pause();
		menu(inOutOfApp, MENU_ITEM_COUNT2, 0, 0);
	}
};

struct Navigation pickMtx[MENU_ITEM_COUNT2] = 
{
		"DEFAULT MATRIX", DefMatrix, 0,
		"ENTER MY MATRIX", EnterMatrix, 0,
		"BACK", Quit, 1
};

void TwoByTwo() 
{
	size = 2;
	menu(pickMtx, MENU_ITEM_COUNT2, 0, 0);
};

void ThreeByThree() 
{
	size = 3;
	menu(pickMtx, MENU_ITEM_COUNT2, 0, 0);
};

void FourByFour() 
{
	size = 4;
	menu(pickMtx, MENU_ITEM_COUNT2, 0, 0);
};

struct Navigation nvOpts[MENU_ITEM_COUNT1] = 
{
		"2x2", TwoByTwo, 0,
		"3x3", ThreeByThree, 0,
		"4x4", FourByFour, 0,
		"EXIT", Quit, 1
};


int main(void) 
{
	SetConsoleTitle(TEXT("Hill cipher encoding program"));
	
	menu(nvOpts, MENU_ITEM_COUNT1, 1, 0);
	return 0;
}