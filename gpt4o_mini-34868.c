//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 4096   // Define size for input buffer
#define OUTPUT_SIZE 8192   // Define size for output buffer

// Function prototypes
void beautify_html(const char *input_file, const char *output_file);
void indent_code(char *line, int indent_level, char *output_line);
int is_tag(const char *token);
int is_closing_tag(const char *token);
void process_file(FILE *input_fp, FILE *output_fp);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return 1;
    }

    beautify_html(argv[1], argv[2]);
    return 0;
}

// Beautifier function
void beautify_html(const char *input_file, const char *output_file) {
    FILE *input_fp = fopen(input_file, "r");
    if (!input_fp) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *output_fp = fopen(output_file, "w");
    if (!output_fp) {
        perror("Error opening output file");
        fclose(input_fp);
        exit(EXIT_FAILURE);
    }

    process_file(input_fp, output_fp);

    fclose(input_fp);
    fclose(output_fp);
}

// Function to process file and beautify HTML
void process_file(FILE *input_fp, FILE *output_fp) {
    char buffer[BUFFER_SIZE];
    char output_line[OUTPUT_SIZE];
    int indent_level = 0;
    
    while (fgets(buffer, BUFFER_SIZE, input_fp) != NULL) {
        char *token = strtok(buffer, " \n");
        while (token) {
            // Check if it is a tag
            if (is_tag(token)) {
                // Adjust indentation and write line
                indent_code(token, indent_level, output_line);
                fputs(output_line, output_fp);

                // Check if it is a closing tag
                if (!is_closing_tag(token) && token[strlen(token) - 1] != '/') {
                    indent_level++;
                } 
                if (is_closing_tag(token)) {
                    indent_level--;
                }
            } else {
                // Handle regular text
                sprintf(output_line, "%*s%s\n", indent_level * 4, "", token);
                fputs(output_line, output_fp);
            }
            token = strtok(NULL, " \n");
        }
    }
}

// Function to check if the token is an HTML tag
int is_tag(const char *token) {
    return (token[0] == '<' && token[strlen(token) - 1] == '>');
}

// Function to check if the token is a closing HTML tag
int is_closing_tag(const char *token) {
    return (token[1] == '/');
}

// Function to indent lines for output
void indent_code(char *line, int indent_level, char *output_line) {
    sprintf(output_line, "%*s%s\n", indent_level * 4, "", line);
}