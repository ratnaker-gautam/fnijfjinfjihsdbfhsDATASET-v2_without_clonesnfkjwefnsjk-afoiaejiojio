//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

size_t my_getline(char **lineptr, size_t *n, FILE *stream) {
    char *buffer = NULL;
    size_t len = 0;
    ssize_t ret;

    if (*lineptr == NULL || *n == 0) {
        *lineptr = malloc(MAX_LINE_LENGTH);
        if (*lineptr == NULL) {
            return -1;
        }
        *n = MAX_LINE_LENGTH;
    }

    buffer = *lineptr;
    while ((ret = getline(&buffer, &len, stream))!= -1) {
        if (len >= *n - 1) {
            char *new_buffer = realloc(buffer, *n + MAX_LINE_LENGTH);
            if (new_buffer == NULL) {
                free(buffer);
                return -1;
            }
            buffer = new_buffer + *n - 1;
            *n += MAX_LINE_LENGTH;
        }
    }

    if (ret!= -1) {
        *(buffer - 1) = '\0';
    }

    return ret;
}

int main(int argc, char **argv) {
    FILE *file;
    char *line = NULL;
    size_t len = 0;
    ssize_t ret;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    while ((ret = my_getline(&line, &len, file))!= -1) {
        printf("Line %zu: %s", ret, line);
    }

    free(line);
    fclose(file);

    return 0;
}