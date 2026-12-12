#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"

int read_line(FILE *file, char **line)
{
    size_t capacity = 256, used = 0;
    char *buffer = malloc(capacity);
    *line = NULL;
    if (buffer == NULL)
        return -1;

    while (fgets(buffer + used, 256, file) != NULL) {
        used += strlen(buffer + used);
        if (used > 0 && buffer[used - 1] == '\n')
            break;
        if (capacity > SIZE_MAX / 2) {
            free(buffer);
            return -1;
        }
        if (capacity - used < 256) {
            char *larger = realloc(buffer, capacity * 2);
            if (larger == NULL) {
                free(buffer);
                return -1;
            }
            buffer = larger;
            capacity *= 2;
        }
    }
    if (ferror(file) || used == 0) {
        free(buffer);
        return ferror(file) ? -1 : 0;
    }
    *line = buffer;
    return 1;
}

int parse_stack(const char *line, Node **top)
{
    Node *result = NULL;
    *top = NULL;
    while (*line != '\0') {
        char *end;
        long value;
        while (isspace((unsigned char)*line))
            line++;
        if (*line == '\0')
            break;
        errno = 0;
        value = strtol(line, &end, 10);
        if (end == line || errno == ERANGE || value < INT_MIN || value > INT_MAX ||
            (*end != '\0' && !isspace((unsigned char)*end))) {
            free_stack(result);
            return 0;
        }
        if (!push(&result, (int)value)) {
            free_stack(result);
            return -1;
        }
        line = end;
    }

    *top = reverse_stack(result);
    return *top != NULL;
}
