//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int line;
    int col;
} position_t;

void custom_error(char *message, position_t pos) {
    fprintf(stderr, "%s at line %d, column %d\n", message, pos.line, pos.col);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        custom_error("Incorrect number of command line arguments", (position_t){1, 1});
        exit(EXIT_FAILURE);
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        custom_error("Could not open file", (position_t){1, 1});
        exit(EXIT_FAILURE);
    }

    int lines = 0, words = 0, chars = 0;
    position_t pos = {1, 1};
    char c;
    bool in_word = false;

    while ((c = fgetc(file)) != EOF) {
        chars++;
        if (c == '\n') {
            lines++;
            pos.line++;
            pos.col = 1;
        } else if (isspace(c) && !in_word) {
            words++;
            pos.col++;
        } else {
            in_word = true;
        }
    }

    fclose(file);

    printf("File '%s' contains:\n", argv[1]);
    printf("  %d lines\n", lines);
    printf("  %d words\n", words);
    printf("  %d characters\n", chars);

    return EXIT_SUCCESS;
}