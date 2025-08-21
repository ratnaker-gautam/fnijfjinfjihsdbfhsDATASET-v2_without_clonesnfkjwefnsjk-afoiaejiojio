//MISTRAL-7B DATASET v1.0 Category: HTML beautifier ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define TAB_WIDTH 4

void error(char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

size_t my_strlen(const char *str) {
    size_t len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

int is_whitespace(char c) {
    return (isspace((unsigned char)c));
}

void indent(int level) {
    for (int i = 0; i < level * TAB_WIDTH; i++) {
        putchar('\t');
    }
}

void process_line(char *line, int *level, int last_was_tag) {
    int i = 0;
    while (line[i] != '\0') {
        if (last_was_tag && (line[i] == '>')) {
            putchar('>');
            indent(*level);
            putchar('\n');
            last_was_tag = 0;
            i++;
            continue;
        }

        if (line[i] == '<') {
            if (last_was_tag) {
                putchar(' ');
            }
            indent(*level);
            putchar('<');
            (*level)++;
            last_was_tag = 1;
            i++;
            continue;
        }

        if (is_whitespace(line[i])) {
            if (last_was_tag) {
                putchar(' ');
            }
            i++;
            continue;
        }

        putchar(line[i]);
        i++;
    }

    if (!last_was_tag) {
        indent(*level);
        putchar(' ');
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    int level = 0;
    int last_was_tag = 0;

    if (argc != 2) {
        error("Usage: ./beautifier <filename>.html\n");
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        error("Could not open the file.\n");
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file) != NULL) {
        process_line(line, &level, last_was_tag);
    }

    fclose(input_file);
    return 0;
}