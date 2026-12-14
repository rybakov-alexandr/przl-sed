#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		fprintf(stderr, "Неверное количество аргументов\n");
		return 1;
	}

	char *command = argv[2];
	size_t len = strlen(command);

	char *pattern = NULL;
	char *replacement = NULL;

	if (len >= 5 && command[0] == 's' &&
			command[1] == '/' && command[len - 1] == '/')
	{
		pattern = command + 2;
		char *separator = strchr(pattern, '/');

		if (separator == NULL || separator == pattern ||
				separator == command + len - 1)
		{
			fprintf(stderr, "Неверный формат команды замены\n");
			return 1;
		}

		*separator = '\0';
		replacement = separator + 1;
		command[len - 1] = '\0';

		if (strchr(replacement, '/') != NULL)
		{
			fprintf(stderr, "Лишний разделитель\n");
			return 1;
		}

		printf("Шаблон: %s\n", pattern);
		printf("Замена: %s\n", replacement);
	}
	else if (len >= 4 && command[0] == '/' &&
			command[len - 1] == 'd' && command[len - 2] == '/')
	{
		pattern = command + 1;
		command[len - 2] = '\0';

		if (strchr(pattern, '/') != NULL)
		{
			fprintf(stderr, "Лишний разделитель\n");
			return 1;
		}

		printf("Шаблон удаления: %s\n", pattern);
	}
	else
	{
		fprintf(stderr, "Неизвестная команда\n");
		return 1;
	}

	FILE *file = fopen(argv[1], "r");

	if (file == NULL)
	{
		fprintf(stderr, "Не удалось открыть файл\n");
		return 1;
	}

	regex_t regex;

	int status = regcomp(&regex, pattern, REG_EXTENDED);

	if (status != 0)
	{
		char error[256];

		regerror(status, &regex, error, sizeof(error));

		fprintf(stderr, "Ошибка регулярного выражения: %s\n", error);

		fclose(file);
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
		regfree(&regex);
		free(line);
		fclose(file);
		return 1;
	}
	regfree(&regex);
	free(line);
	fclose(file);

	return 0;
}
