//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: mathematical
/*
 * HTML Beautifier
 *
 * This program takes in a HTML file and formats it in a more readable way.
 * It uses a mathematical approach to determine the indentation and spacing of the HTML elements.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INDENT_SIZE 4

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    int c;
    int indent_level = 0;
    int last_char_was_newline = 0;
    while ((c = fgetc(input_file)) != EOF) {
        if (c == '<') {
            indent_level++;
            printf("\n%*s", indent_level * INDENT_SIZE, "");
            last_char_was_newline = 0;
        } else if (c == '>') {
            indent_level--;
            last_char_was_newline = 0;
        } else if (c == '\n') {
            printf("\n");
            last_char_was_newline = 1;
        } else {
            if (!last_char_was_newline) {
                printf(" ");
            }
            last_char_was_newline = 0;
        }
    }

    fclose(input_file);

    return 0;
}