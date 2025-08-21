//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 100

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;

        // Scan the line for HTML tags
        while (*ptr) {
            if (*ptr == '<') {
                // If we were not inside a tag, we are now entering one
                if (!in_tag) {
                    in_tag = 1;

                    // Print indentation
                    for (int i = 0; i < indent_level; i++) {
                        fprintf(output, "    ");  // 4 spaces for indentation
                    }
                }

                // Check for closing tag
                if (*(ptr + 1) == '/') {
                    indent_level--;
                }
                // Print the tag
                while (*ptr && *ptr != '>') {
                    fputc(*ptr++, output);
                }
                fputc(*ptr++, output);  // Print the closing '>'
                
                // If it's a closing tag, decrease indent level after
                if (ptr[-2] == '/') {
                    in_tag = 0; // Self-closing tag
                } else if (*(ptr - 1) == '/') {
                    // Do nothing, self-closing tag like <br />
                    in_tag = 0;
                } else {
                    in_tag = 0; // Opening tag
                    indent_level++;
                }
            } else if (*ptr == '\n') {
                // End of line
                fputc(*ptr, output);
                break; // Break to go to the next line
            } else {
                // It's plain text, just print it
                if (!in_tag && line[0] != '\n') {
                    for (int i = 0; i < indent_level; i++) {
                        fprintf(output, "    ");  // 4 spaces for indentation
                    }
                }
                fputc(*ptr++, output);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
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

    printf("HTML beautification completed successfully!\n");
    return EXIT_SUCCESS;
}