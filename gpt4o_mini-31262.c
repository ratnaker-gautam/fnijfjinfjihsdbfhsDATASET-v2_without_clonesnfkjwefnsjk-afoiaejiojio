//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

// Function to beautify HTML content
void beautify_html(const char *input_file, const char *output_file) {
    FILE *input = fopen(input_file, "r");
    if (input == NULL) {
        perror("Error opening input file");
        return;
    }

    FILE *output = fopen(output_file, "w");
    if (output == NULL) {
        perror("Error opening output file");
        fclose(input);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0; // flag to track if inside a tag

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;
        while (*ptr) {
            // Check for opening tags
            if (*ptr == '<' && *(ptr + 1) != '/') {
                // Print current indentation
                for (int i = 0; i < indent_level; i++) {
                    fprintf(output, " ");
                }
                fprintf(output, "%s", ptr);
                in_tag = 1; // we are now inside a tag
                // Increment indent level for multi-line opening tags
                indent_level += INDENT_SIZE;
                break; // move to next line
            } 
            // Check for closing tags
            else if (*ptr == '<' && *(ptr + 1) == '/') {
                indent_level -= INDENT_SIZE; // decrement indent level
                if (indent_level < 0) indent_level = 0; // prevent negative indent
                // Print current indentation
                for (int i = 0; i < indent_level; i++) {
                    fprintf(output, " ");
                }
                fprintf(output, "%s", ptr);
                in_tag = 1; // we are still inside a tag
                break; // move to next line
            }

            // If we are not in a tag, print content with indenting
            if (!in_tag) {
                // Print current indentation
                for (int i = 0; i < indent_level; i++) {
                    fprintf(output, " ");
                }
                fprintf(output, "%s", line);
                break; // move to next line
            }
            ptr++;
        }
    }

    fclose(input);
    fclose(output);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return 1;
    }

    beautify_html(argv[1], argv[2]);
    
    printf("HTML beautification completed! Check the output file: %s\n", argv[2]);
    return 0;
}