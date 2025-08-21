//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

void indent_line(char *line, int level) {
    // Create a new line with indentation
    char indented_line[MAX_LINE_LENGTH + INDENT_SIZE] = {0};
    
    for (int i = 0; i < level * INDENT_SIZE; i++) {
        indented_line[i] = ' ';
    }
    
    strcat(indented_line, line);
    strcpy(line, indented_line);
}

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;
        
        // Iterate through the line to process indentation
        while (*ptr) {
            // Check for opening tags
            if (*ptr == '<' && *(ptr + 1) != '/') {
                indent_line(ptr, indent_level);
                in_tag = 1;
                indent_level++;
            }
            // Check for closing tags
            else if (*ptr == '<' && *(ptr + 1) == '/') {
                indent_level--;
                indent_line(ptr, indent_level);
                in_tag = 1;
            }
            ptr++;
        }
        
        // Write the processed line to the output file
        fputs(line, output);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification complete. Output saved to %s\n", argv[2]);
    return EXIT_SUCCESS;
}