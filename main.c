#include <stdio.h>
#include <stdlib.h>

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
	char *line = NULL;
	size_t capacity = 0;
	while (getline(&line, &capacity, file) != -1)
	{
		printf("%s", line);
	}
	if (ferror(file))
	{
		fprintf(stderr, "Ошибка чтения файла\n");
		free(line);
		fclose(file);
		return 1;
	}
	free(line);
	fclose(file);
	return 0;
}
