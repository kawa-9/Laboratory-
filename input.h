#ifndef INPUT_H
#define INPUT_H
#include "stack.h"

int read_line(FILE *file, char **line);

int parse_stack(const char *line, Node **top);
#endif
