//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 4096
#define INDENT_SIZE 4

void write_with_indent(FILE *output, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        fprintf(output, " ");
    }
}

void format_html(FILE *input, FILE *output) {
    char buffer[BUFFER_SIZE];
    int indent_level = 0;
    int inside_tag = 0;

    while (fgets(buffer, BUFFER_SIZE, input)) {
        char *ptr = buffer;

        while (*ptr) {
            if (*ptr == '<') {
                if (ptr[1] == '/') {
                    // Closing tag
                    indent_level--;
                    write_with_indent(output, indent_level);
                    fputs(ptr, output);
                    inside_tag = 1;
                } else {
                    // Opening tag
                    write_with_indent(output, indent_level);
                    fputs(ptr, output);
                    inside_tag = 1;
                    indent_level++;
                }

                // Move to end of tag
                while (*ptr && *ptr != '>') {
                    ptr++;
                }

                if (*ptr) {
                    ptr++; // to include the '>'
                }
                inside_tag = 0;
                // New line after a tag
                fputc('\n', output);
            } else {
                // Normal text
                if (!inside_tag) {
                    write_with_indent(output, indent_level);
                }
                fputc(*ptr, output);
                ptr++;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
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

    format_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification completed successfully.\n");
    return EXIT_SUCCESS;
}