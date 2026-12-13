#include <stdio.h>

int main (int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Неверное количество аргументов\n");
        	return 1;
    	}
	FILE *file = fopen(argv[1], "r");
	if (file == NULL)
	{
		fprintf(stderr, "Не удалось открыть файл\n");
		return 1;
	}
	fclose(file);
	return 0;
}
