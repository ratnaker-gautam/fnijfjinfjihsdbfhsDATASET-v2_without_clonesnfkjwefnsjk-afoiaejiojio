//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

void indent(FILE *output, int level) {
    for (int i = 0; i < level; i++) {
        fprintf(output, "%*s", INDENT_SIZE, " ");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input = fopen(argv[1], "r");
    if (!input) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output = fopen(argv[2], "w");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int is_inside_tag = 0;

    while (fgets(line, MAX_LINE_LENGTH, input)) {
        char *ptr = line;
        while (*ptr) {
            if (*ptr == '<') {
                // Start of a tag
                if (*(ptr + 1) == '/') {
                    // Closing tag
                    indent_level--;
                    indent(output, indent_level);
                    is_inside_tag = 0;
                } else {
                    // Opening tag
                    indent(output, indent_level);
                    is_inside_tag = 1;
                }

                // Write the tag to output
                while (*ptr && *ptr != '>') {
                    fputc(*ptr, output);
                    ptr++;
                }
                // Write the closing '>'
                fputc(*ptr, output);
                if (!strstr(ptr, "/>")) {
                    indent_level++;
                }
                break; // Exit the line processing
            } else {
                // Text before tag
                if (!is_inside_tag) {
                    indent(output, indent_level);
                    while (*ptr && *ptr != '<') {
                        fputc(*ptr, output);
                        ptr++;
                    }
                }
                // Move to the next character
                ptr++;
            }
        }
        fputc('\n', output); // Write the newline for each line processed
    }

    fclose(input);
    fclose(output);
    printf("HTML beautification complete. Output saved to %s\n", argv[2]);
    return EXIT_SUCCESS;
}