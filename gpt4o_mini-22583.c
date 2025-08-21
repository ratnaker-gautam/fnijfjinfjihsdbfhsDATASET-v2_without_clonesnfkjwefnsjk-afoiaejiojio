//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 100

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;
    int is_closing_tag = 0;

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;
        while (*ptr) {
            // Check for opening tag
            if (*ptr == '<' && *(ptr + 1) != '/') {
                in_tag = 1;
                if (indent_level > 0) {
                    fprintf(output, "\n");
                }
                fprintf(output, "%*s", indent_level * 4, "");
                fprintf(output, "%s", ptr);
                indent_level++;
            }
            // Check for closing tag
            else if (*ptr == '<' && *(ptr + 1) == '/') {
                indent_level--;
                in_tag = 1;
                is_closing_tag = 1;
                fprintf(output, "\n%*s", indent_level * 4, "");
                fprintf(output, "%s", ptr);
            }
            // If just text content
            else {
                if (in_tag && !is_closing_tag) {
                    fprintf(output, "\n%*s", indent_level * 4, "");
                }
                fprintf(output, "%c", *ptr);
            }
            
            // Prepare for the next character
            if (*ptr == '>') {
                in_tag = 0;
                is_closing_tag = 0;
            }
            ptr++;
        }
    }
}

void process_html_file(const char *input_filename, const char *output_filename) {
    FILE *input = fopen(input_filename, "r");
    if (input == NULL) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *output = fopen(output_filename, "w");
    if (output == NULL) {
        perror("Error opening output file");
        fclose(input);
        exit(EXIT_FAILURE);
    }

    beautify_html(input, output);
    fclose(input);
    fclose(output);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_filename = argv[1];
    const char *output_filename = argv[2];

    process_html_file(input_filename, output_filename);
    printf("HTML beautification complete. Output saved to: %s\n", output_filename);

    return EXIT_SUCCESS;
}