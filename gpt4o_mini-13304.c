//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT_LEVEL 50

void beautify_html(const char *input_file, const char *output_file);
void indent_line(char *line, int indent_level, FILE *output);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file.html> <output_file.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];

    beautify_html(input_file, output_file);

    printf("HTML beautification completed. Output saved to: %s\n", output_file);
    return EXIT_SUCCESS;
}

void beautify_html(const char *input_file, const char *output_file) {
    FILE *input = fopen(input_file, "r");
    if (!input) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *output = fopen(output_file, "w");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input)) {
        char *p = line;

        // Increment indent level for opening tags
        while (*p) {
            if (strncmp(p, "<script", 7) == 0 || strncmp(p, "<style", 6) == 0) {
                indent_line(line, indent_level, output);
                indent_level++;
                break;
            }
            if (*p == '<' && *(p + 1) != '/') {
                indent_line(line, indent_level, output);
                indent_level++;
                break;
            }
            if (*p == '<' && *(p + 1) == '/') {
                indent_level--;
                indent_line(line, indent_level, output);
                break;
            }
            p++;
        }

        // Decrement indent level for closing tags
        if (indent_level < 0) {
            indent_level = 0;
        }
    }

    fclose(input);
    fclose(output);
}

void indent_line(char *line, int indent_level, FILE *output) {
    for (int i = 0; i < indent_level; i++) {
        fputs("  ", output); // Two spaces per indent level
    }
    fputs(line, output);
}