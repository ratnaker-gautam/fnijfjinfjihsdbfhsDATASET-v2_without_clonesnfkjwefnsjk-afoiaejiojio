//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

void beautify_html(FILE *input, FILE *output) {
    char buffer[BUFFER_SIZE];
    int indent_level = 0;
    int inside_tag = 0;

    while (fgets(buffer, sizeof(buffer), input)) {
        char *ptr = buffer;

        while (*ptr) {
            if (*ptr == '<') {
                // Open tag, print indentation
                if (ptr[1] != '/') {
                    // If it's a start tag increment the level, print indent, and then the tag
                    for (int i = 0; i < indent_level * INDENT_SIZE; i++) {
                        fputc(' ', output); 
                    }
                    fputs(ptr, output);
                    indent_level++;  // Increase for the next line (if there's an end tag)
                } else {
                    // If it's an end tag, decrease level before printing
                    indent_level--;
                    for (int i = 0; i < indent_level * INDENT_SIZE; i++) {
                        fputc(' ', output);
                    }
                    fputs(ptr, output);
                }
                inside_tag = 1;
                while (*ptr != '>') ptr++; // Skip to the end of the tag
                ptr++; // Move past '>'
                fputc('\n', output); // New line after each tag
            } else if (*ptr == '/' && inside_tag == 1) {
                // If we encounter a self-closing tag
                fputc(' ', output); // Add space before ending the tag
                fputc('\n', output);
                inside_tag = 0; // Resetting after handling tag
            } else {
                // If we're in text outside of a tag
                if (inside_tag == 0) {
                    fputs(buffer, output);
                    break; // Break to next line
                }
            }
            ptr++; // Move to the next character
        }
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

    beautify_html(input, output);

    fclose(input);
    fclose(output);

    printf("HTML beautification complete. Output saved to '%s'.\n", argv[2]);
    return EXIT_SUCCESS;
}