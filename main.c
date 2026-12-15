#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

void print_regex_error(int status, const regex_t *regex)
{
	char error[256];

	regerror(status, regex, error, sizeof(error));

	fprintf(stderr, "Ошибка регулярного выражения: %s\n", error);
}

int replace_all(FILE *out, const regex_t *regex,
		const char *line, const char *replacement)
{
	const char *cursor = line;
	int previous_nonempty = 0;

	while (1)
	{
		regmatch_t match;

		int flags = (cursor == line) ? 0 : REG_NOTBOL;

		int result = regexec(regex, cursor, 1, &match, flags);

		if (result == REG_NOMATCH)
		{
			return fputs(cursor, out) == EOF;
		}

		if (result != 0)
		{
			print_regex_error(result, regex);
			return 1;
		}

		size_t prefix = (size_t)match.rm_so;

		if (fwrite(cursor, 1, prefix, out) != prefix)
		{
			return 1;
		}

		int empty = (match.rm_so == match.rm_eo);

		if (!(empty && previous_nonempty && prefix == 0))
		{
			if (fputs(replacement, out) == EOF)
			{
				return 1;
			}
		}

		cursor += match.rm_eo;
		previous_nonempty = !empty;

		if (empty)
		{
			if (*cursor == '\0')
			{
				return 0;
			}

			if (fputc((unsigned char)*cursor, out) == EOF)
			{
				return 1;
			}

			cursor++;
		}
	}
}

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
		print_regex_error(status, &regex);
		fclose(file);
		return 1;
	}

	char *line = NULL;
	size_t capacity = 0;
	int exit_code = 0;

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
				print_regex_error(result, &regex);
				exit_code = 1;
				break;
			}

			if (fputs(line, stdout) == EOF)
			{
				exit_code = 1;
				break;
			}
		}
		else if (replace_all(stdout, &regex, line, replacement) != 0)
		{
			exit_code = 1;
			break;
		}

		if (has_newline && putchar('\n') == EOF)
		{
			exit_code = 1;
			break;
		}
	}

	if (exit_code == 0 && (ferror(file) || !feof(file)))
	{
		fprintf(stderr, "Ошибка чтения файла\n");
		exit_code = 1;
	}

	if (fflush(stdout) == EOF || ferror(stdout))
	{
		fprintf(stderr, "Ошибка вывода\n");
		exit_code = 1;
	}

	regfree(&regex);
	free(line);

	if (fclose(file) != 0)
	{
		fprintf(stderr, "Ошибка закрытия файла\n");
		exit_code = 1;
	}

	return exit_code;
}
