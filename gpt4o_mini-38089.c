//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 100

// Function to print an indented line
void print_indented_line(int indent_level, const char *line) {
    // Print the right amount of indentation
    for (int i = 0; i < indent_level; i++) {
        printf("\t");
    }
    printf("%s\n", line);
}

// Function to check if the line is a closing tag
int is_closing_tag(const char *line) {
    return (line[0] == '<' && line[1] == '/' && line[strlen(line) - 1] == '>');
}

// Function to handle indentation based on tag types
void beautify_html(FILE *input) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input) != NULL) {
        // Trim leading whitespaces
        char *trimmed_line = line;
        while (isspace((unsigned char)*trimmed_line)) trimmed_line++;
        
        // Handle closing tag
        if (is_closing_tag(trimmed_line)) {
            indent_level--;
        }

        // Print the line with the current indentation
        print_indented_line(indent_level, trimmed_line);

        // Handle opening tags or self-closing tags
        if (trimmed_line[0] == '<' && trimmed_line[strlen(trimmed_line) - 1] != '/') {
            if (trimmed_line[1] != '/') {
                indent_level++;
            }
        }
    }
}

int main() {
    printf("Enter HTML code line by line (Ctrl+D to end input):\n");
    beautify_html(stdin);
    return 0;
}