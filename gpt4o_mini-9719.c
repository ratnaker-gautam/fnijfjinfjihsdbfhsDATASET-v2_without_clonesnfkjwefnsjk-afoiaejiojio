//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TAG_LENGTH 256

// Function to check if a character is a whitespace
int is_whitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

// Function to strip leading whitespace from a string
void strip_leading_whitespace(char *line) {
    while (*line && is_whitespace(*line)) {
        line++;
    }
}

// Function to handle indentation logic
void process_html_tags(FILE *input_file, FILE *output_file) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input_file)) {
        strip_leading_whitespace(line);
        
        // Check for opening and closing tags
        char *open_tag = strstr(line, "<");
        char *close_tag = strstr(line, ">");
        
        if (open_tag && close_tag) {
            // Write line with indentation
            for (int i = 0; i < indent_level; i++) {
                fputs("    ", output_file);
            }
            
            fputs(line, output_file);

            // Adjust indentation for open and close tags
            if (line[1] != '/') { // Not a closing tag
                if (line[1] != '!') { // Not a DOCTYPE
                    indent_level++;
                }
            }
            // Check if it's a closing tag
            if (line[1] == '/') {
                indent_level--;
            }
        }
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input-html-file> <output-html-file>\n", argv[0]);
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

    process_html_tags(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification completed! Output saved to %s\n", argv[2]);

    return EXIT_SUCCESS;
}