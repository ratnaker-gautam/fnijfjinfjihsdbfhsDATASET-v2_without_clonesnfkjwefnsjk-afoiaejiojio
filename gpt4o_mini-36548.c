//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_STRING "    "
#define TAB_SIZE 4

// Function to determine if a character is whitespace
int is_whitespace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n';
}

// Function to beautify a single line of HTML
void beautify_line(char* line, FILE* output) {
    int indent_level = 0;
    char *pos = line;
    char *token;

    // Tokenize and process each part of the line
    while ((token = strtok(pos, " <>\n")) != NULL) {
        if (strcmp(token, "html") == 0 || strcmp(token, "body") == 0 || 
            strcmp(token, "head") == 0 || strcmp(token, "/html") == 0 || 
            strcmp(token, "/body") == 0 || strcmp(token, "/head") == 0) {
                // Handle opening and closing tags for major sections
                if (line[pos - line - strlen(token) - 1] == '/') {
                    indent_level--;
                }
                fprintf(output, "%*s<%s>\n", indent_level * TAB_SIZE, "", token);
                if (line[pos - line - strlen(token) - 1] != '/') {
                    indent_level++;
                }
        } else if (is_whitespace(token[0])) {
            // Ignore whitespace
            continue;
        } else {
            // Write other tags or text
            fprintf(output, "%*s<%s>\n", indent_level * TAB_SIZE, "", token);
        }
        pos = NULL; // Continue tokenizing the same line
    }
}

// Main beautifier function
void beautify_html(FILE* input, FILE* output) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), input) != NULL) {
        beautify_line(line, output);
    }
}

// Main entry point
int main(int argc, char* argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <inputfile.html> <outputfile.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* input = fopen(argv[1], "r");
    if (input == NULL) {
        perror("Could not open input file");
        return EXIT_FAILURE;
    }

    FILE* output = fopen(argv[2], "w");
    if (output == NULL) {
        perror("Could not open output file");
        fclose(input);
        return EXIT_FAILURE;
    }

    beautify_html(input, output);

    fclose(input);
    fclose(output);
    
    printf("HTML beautification complete! Check the output file: %s\n", argv[2]);
    return EXIT_SUCCESS;
}