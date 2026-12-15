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
		size_t line_len = strlen(line);
		int has_newline = 0;

		if (line_len > 0 && line[line_len - 1] == '\n')
		{
			line[line_len - 1] = '\0';
			has_newline = 1;
		}

		if (replacement == NULL)
		{
			int result = regexec(&regex, line, 0, NULL, 0);

			if (result == 0)
			{
				continue;
			}

			if (result != REG_NOMATCH)
			{
				char error[256];

				regerror(result, &regex, error, sizeof(error));

				fprintf(stderr, "Ошибка поиска: %s\n", error);

				regfree(&regex);
				free(line);
				fclose(file);
				return 1;
			}
		}

		printf("%s", line);

		if (has_newline == 1)
		{
			printf("\n");
		}
	}

	int exit_code = 0;

	if (ferror(file) || !feof(file))
	{
		fprintf(stderr, "Ошибка чтения файла\n");
		exit_code = 1;
	}

	regfree(&regex);
	free(line);
	fclose(file);

	return exit_code;
}
