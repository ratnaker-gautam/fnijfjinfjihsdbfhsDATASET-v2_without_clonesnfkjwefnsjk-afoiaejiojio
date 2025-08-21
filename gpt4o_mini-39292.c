//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SPACES 4

void print_indent(FILE *output, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        fprintf(output, " ");
    }
}

int is_opening_tag(const char *tag) {
    return tag[0] != '/' && tag[0] != '!';
}

int is_closing_tag(const char *tag) {
    return tag[0] == '/';
}

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input)) {
        char *token = strtok(line, " ");
        
        // Process line if it starts with '<'
        if (token && token[0] == '<') {
            // Check if it's a closing tag
            if (is_closing_tag(token + 1)) {
                indent_level--; // Decrease indent for closing tag
            }

            print_indent(output, indent_level * INDENT_SPACES);
            fprintf(output, "%s\n", line);

            // After closing tag, avoid incrementing indent until next opening tag
            if (!is_closing_tag(token + 1)) {
                if (!is_opening_tag(token + 1) || strstr(token + 1, "/>")) {
                    // Self-closing tag or non-opening tag, do not increase indent
                } else {
                    indent_level++; // Increase indent for opening tag
                }
            }
        } else {
            // For lines without tags, just print as is
            print_indent(output, indent_level * INDENT_SPACES);
            fprintf(output, "%s", line);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open input file
    FILE *input = fopen(argv[1], "r");
    if (!input) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    // Open output file
    FILE *output = fopen(argv[2], "w");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        return EXIT_FAILURE;
    }

    // Beautify the HTML
    beautify_html(input, output);

    // Close files
    fclose(input);
    fclose(output);

    printf("HTML beautification complete. Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}