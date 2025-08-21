//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

void beautify_html(FILE *input, FILE *output) {
    int indent_level = 0;
    char buffer[BUFFER_SIZE];

    while (fgets(buffer, BUFFER_SIZE, input)) {
        char *ptr = buffer;

        // Traverse buffer and beautify output
        while (*ptr != '\0') {
            // Handle opening tags
            if (*ptr == '<' && *(ptr + 1) != '/') {
                fprintf(output, "%*s<", indent_level * INDENT_SIZE, "");
                while (*ptr != '>' && *ptr != '\0') {
                    fputc(*ptr++, output);
                }
                fputc('>', output);
                fputc('\n', output);
                indent_level++;
            }
            // Handle closing tags
            else if (*ptr == '<' && *(ptr + 1) == '/') {
                indent_level--;
                fprintf(output, "%*s<", indent_level * INDENT_SIZE, "");
                while (*ptr != '>' && *ptr != '\0') {
                    fputc(*ptr++, output);
                }
                fputc('>', output);
                fputc('\n', output);
            } 
            // Handle self-closing tags
            else if (*ptr == '<' && *(ptr + 1) != '/' && *(ptr + 2) == '/') {
                fprintf(output, "%*s<", indent_level * INDENT_SIZE, "");
                while (*ptr != '>' && *ptr != '\0') {
                    fputc(*ptr++, output);
                }
                fputc('>', output);
                fputc('\n', output);
            }
            // Handle other characters
            else {
                fputc(*ptr, output);
            }

            if (*ptr != '\0') ptr++;
        }
    }
}

void display_usage() {
    printf("Usage: beautify_html <input_file> <output_file>\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_usage();
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    return EXIT_SUCCESS;
}