#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Неверное количество аргументов\n");
        return 1;
    }

    char *command = argv[2];
    size_t len = strlen(command);

    if (len >= 5 && command[0] == 's' &&
        command[1] == '/' && command[len - 1] == '/')
    {
        char *pattern = command + 2;
        char *separator = strchr(pattern, '/');

        if (separator == NULL || separator == pattern ||
            separator == command + len - 1)
        {
            fprintf(stderr, "Неверный формат команды замены\n");
            return 1;
        }

        *separator = '\0';

        char *replacement = separator + 1;
        command[len - 1] = '\0';

        if (strchr(replacement, '/') != NULL)
        {
            fprintf(stderr, "Лишний разделитель\n");
            return 1;
        }

        printf("Шаблон: %s\n", pattern);
        printf("Замена: %s\n", replacement);
    }
    
	else if (len >= 4 && command[0] == '/' && command[len - 1] == 'd' && command[len - 2] == '/')
{
    char *pattern = command + 1;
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
