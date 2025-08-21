//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define MAX_INDENT 100

void beautify_html(FILE *input, FILE *output) {
    char buffer[MAX_BUFFER];
    int indent_level = 0;
    int in_tag = 0;

    while (fgets(buffer, MAX_BUFFER, input)) {
        char *ptr = buffer;

        while (*ptr) {
            if (*ptr == '<') {
                if (*(ptr + 1) == '/') { // Closing tag
                    indent_level--;
                    if (indent_level < 0) indent_level = 0; // Prevent negative indentation
                    fprintf(output, "\n");
                    for (int i = 0; i < indent_level; i++) {
                        fprintf(output, "    "); // 4 spaces for indent
                    }
                }
                fprintf(output, "%s", ptr);
                in_tag = 1; // We've entered a tag
                ptr++;
            } else if (*ptr == '>') {
                fprintf(output, "%s", ptr);
                in_tag = 0; // We've exited a tag
                ptr++;
                if (*(ptr) && (*(ptr) != '\n')) {
                    fprintf(output, "\n");
                    for (int i = 0; i < indent_level; i++) {
                        fprintf(output, "    "); // 4 spaces for indent
                    }
                }
                if (*(ptr - 1) != '/') { // Not a self-closing tag
                    if (*(ptr) != '<' && *ptr != '\0') {
                        indent_level++; // Increase indent for child elements
                    }
                }
            } else {
                if (!in_tag) {
                    // Only print the text when we're not inside a tag
                    fputc(*ptr, output);
                }
                ptr++;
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

    printf("HTML beautification completed successfully:\nOutput written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}