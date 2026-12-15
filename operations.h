#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <stdio.h>
#include <regex.h>

void print_regex_error(int status, const regex_t *regex);

int replace_all(FILE *out, const regex_t *regex,
                const char *line, const char *replacement);

#endif
