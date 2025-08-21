//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_BUFFER 1024
#define INDENT_SIZE 4

void beautify_html(FILE *input, FILE *output) {
    char line[LINE_BUFFER];
    int indent_level = 0;
    int i;

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;
        char *tag;

        // Check for opening tag
        if ((tag = strstr(ptr, "<")) != NULL) {
            // Print indentation
            for (i = 0; i < indent_level; i++) {
                fprintf(output, " ");
            }

            // Handle closing tag
            if (tag[1] == '/') {
                indent_level -= INDENT_SIZE;
            }

            fprintf(output, "%s", line);
            
            // Check for opening tag
            if (tag[1] != '/') {
                indent_level += INDENT_SIZE;
            }
        } else {
            // Print regular line without indentation
            fprintf(output, "%s", line);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        fprintf(stderr, "Error: Could not open file %s for reading.\n", argv[1]);
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (!output_file) {
        fprintf(stderr, "Error: Could not open file %s for writing.\n", argv[2]);
        fclose(input_file);
        return EXIT_FAILURE;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification completed successfully.\n");
    return EXIT_SUCCESS;
}