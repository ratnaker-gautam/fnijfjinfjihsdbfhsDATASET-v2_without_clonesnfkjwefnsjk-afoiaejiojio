//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

void beautify_html(FILE *input_file, FILE *output_file) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;

    while (fgets(line, sizeof(line), input_file)) {
        char *pos = line;
        indent_level += (strstr(line, "</") != NULL) ? -1 : 0; // Decrease indent if closing tag found
        for (int i = 0; i < indent_level; i++) {
            fputs("    ", output_file); // Indentation using 4 spaces
        }

        // Process each character in the line
        while (*pos) {
            if (*pos == '<') {
                in_tag = 1; // Beginning of a tag
                fputc(*pos, output_file);
                if (*(pos + 1) != '/') {
                    indent_level++; // Increase indent if opening tag
                }
            } else if (*pos == '>') {
                in_tag = 0; // End of a tag
                fputc(*pos, output_file);
                indent_level--; // Decrease indent after closing tag
            } else {
                fputc(*pos, output_file); // Print character
            }

            pos++;
        }

        // Add a new line after processing the line
        fputc('\n', output_file);
        if (!in_tag) {
            indent_level++; // Increase the indent for the next line that is not in a tag
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input.html> <output.html>\n", argv[0]);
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

    printf("Beautification complete. Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}