//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENTATION_STEP "  "  // two spaces for indentation
#define BUFFER_SIZE 4096

void beautify_html(const char *input_filename, const char *output_filename) {
    FILE *input_file = fopen(input_filename, "r");
    if (!input_file) {
        perror("Error opening input file");
        return;
    }

    FILE *output_file = fopen(output_filename, "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return;
    }

    int indent_level = 0;
    char line[MAX_LINE_LENGTH];
    char buffer[BUFFER_SIZE];
    
    while (fgets(line, sizeof(line), input_file)) {
        char *ptr = line;
        // Remove leading whitespace and check for opening or closing tags
        while (*ptr == ' ' || *ptr == '\t') ptr++;

        // Check for close tags
        if (strncmp(ptr, "</", 2) == 0) {
            indent_level--;
        }

        // Write indentations
        for (int i = 0; i < indent_level; i++) {
            fputs(INDENTATION_STEP, output_file);
        }
        
        fputs(ptr, output_file);

        // Check for opening tags
        if (strchr(ptr, '<') && strchr(ptr, '>') && ptr[1] != '/') {
            if (ptr[0] != '<' || strncmp(ptr+1, "meta", 4) != 0) {
                indent_level++;
            }
        }

        // Check for self-closing tags (like <img />, <br />, etc.)
        if (strchr(ptr, '/') && strchr(ptr, '>') && ptr[strlen(ptr) - 2] == '/') {
            indent_level--;
        }
    }

    fclose(input_file);
    fclose(output_file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);

    printf("HTML beautification completed. Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}