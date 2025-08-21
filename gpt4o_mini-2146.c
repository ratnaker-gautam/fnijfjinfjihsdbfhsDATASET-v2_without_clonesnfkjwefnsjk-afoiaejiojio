//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;

        // Check for opening and closing tags to adjust indentation
        while (*ptr) {
            // Output the line with indentation
            if (*ptr == '<') {
                // Check for closing tag
                if (*(ptr + 1) == '/') {
                    indent_level--; // decrease indentation level for closing tags
                }

                // Print indentation
                for (int i = 0; i < indent_level * INDENT_SIZE; i++) {
                    fputc(' ', output);
                }

                // Print tag
                while (*ptr && *ptr != '>') {
                    fputc(*ptr, output);
                    ptr++;
                }
                fputc(*ptr, output);
                ptr++;

                // Check for opening tag
                if (*(ptr - 2) != '/') { // Skip self-closing tags
                    if (*(ptr - 2) == '>') {
                        indent_level++; // increase indentation level for opening tags
                    }
                }

                fputc('\n', output); // Move to the next line after a tag
                in_tag = 1;
            } else {
                // If not in a tag, continue printing the content
                if (!in_tag && *ptr != '\n') {
                    // Print indentation
                    for (int i = 0; i < indent_level * INDENT_SIZE; i++) {
                        fputc(' ', output);
                    }
                    in_tag = 0; // Reset tag status
                }

                fputc(*ptr, output);
                ptr++;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification complete! Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}