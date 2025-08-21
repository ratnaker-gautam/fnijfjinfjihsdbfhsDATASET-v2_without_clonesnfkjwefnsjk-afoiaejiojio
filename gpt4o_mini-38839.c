//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 256

// Function prototypes
void beautify_html(FILE *input_file, FILE *output_file);
void indent(FILE *output_file, int level);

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

    printf("HTML beautification complete! Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}

void beautify_html(FILE *input_file, FILE *output_file) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int inside_tag = 0;

    while (fgets(line, sizeof(line), input_file)) {
        char *ptr = line;

        while (*ptr) {
            // Check for opening tag
            if (*ptr == '<' && *(ptr + 1) != '/') {
                if (inside_tag) {
                    fprintf(output_file, "\n");
                }
                indent(output_file, indent_level);
                fprintf(output_file, "%s", ptr);
                if (*(ptr + 1) != '?') { // Ignore XML processing instructions
                    indent_level++;
                }
                inside_tag = 1;
            } 
            // Check for closing tag
            else if (*ptr == '<' && *(ptr + 1) == '/') {
                if (inside_tag) {
                    fprintf(output_file, "\n");
                    indent_level--;
                    indent(output_file, indent_level);
                }
                fprintf(output_file, "%s", ptr);
                inside_tag = 0;
            } 
            // Check for self-closing tag
            else if (*ptr == '/') {
                if (*(ptr + 1) == '>') {
                    fprintf(output_file, "%s", ptr);
                    inside_tag = 0;
                    ptr++; // Move past the '>'
                }
            } 
            // Normal character
            else {
                if (inside_tag && (*ptr == '>' || *ptr == ' ' || *ptr == '\n')) {
                    fprintf(output_file, "%s", ptr);
                    inside_tag = (*ptr != '>' && *ptr != '\n'); // Stay in tag if not closing tag
                } 
                else if (inside_tag) {
                    fprintf(output_file, "%c", *ptr);
                } 
            }
            ptr++;
        }
    }
}

void indent(FILE *output_file, int level) {
    for (int i = 0; i < level; i++) {
        fprintf(output_file, "\t"); // Use tab for indentation
    }
}