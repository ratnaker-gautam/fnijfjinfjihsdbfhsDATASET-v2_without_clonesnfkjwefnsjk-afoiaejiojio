//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indent = 0;
    int in_tag = 0;

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;
        while (*ptr != '\0') {
            // Check for opening tag
            if (*ptr == '<' && *(ptr + 1) != '/') {
                // Print indentations
                for (int i = 0; i < indent; i++) putchar(' ');
                fputs(ptr, output);
                indent += INDENT_SIZE;
                in_tag = 1;
                break;
            }

            // Check for closing tag
            if (*ptr == '<' && *(ptr + 1) == '/') {
                indent -= INDENT_SIZE;
                if (indent < 0) indent = 0; // Prevent negative indent
                // Print indentations first
                for (int i = 0; i < indent; i++) putchar(' ');
                fputs(ptr, output);
                break;
            }

            // Regular characters outside of tags
            if(!in_tag) {
                for (int i = 0; i < indent; i++) putchar(' ');
                in_tag = 0;
                fputs(line, output);
                break;
            }

            ptr++;
        }
    }
}

void print_usage() {
    printf("Usage: html_beautifier <input_file> <output_file>\n");
}

int main(int argc, char **argv) {
    if (argc != 3) {
        print_usage();
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        fclose(input_file);
        fprintf(stderr, "Error opening output file: %s\n", argv[2]);
        return EXIT_FAILURE;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification completed successfully!\n");
    return EXIT_SUCCESS;
}