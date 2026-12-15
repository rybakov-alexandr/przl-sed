#include "operations.h"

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

