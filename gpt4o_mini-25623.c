//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 2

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

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;

    while (fgets(line, sizeof(line), input_fp)) {
        char *ptr = line;

        // Trim leading spaces
        while (*ptr == ' ') {
            ptr++;
        }

        // Check for opening and closing tags
        if (ptr[0] == '<') {
            if (ptr[1] == '/') {  // Closing tag
                indent_level--;
                for (int i = 0; i < INDENT_SIZE * indent_level; i++) {
                    fputc(' ', output_fp);
                }
            } else {  // Opening tag
                for (int i = 0; i < INDENT_SIZE * indent_level; i++) {
                    fputc(' ', output_fp);
                }
                indent_level++;
            }
        } else {
            for (int i = 0; i < INDENT_SIZE * indent_level; i++) {
                fputc(' ', output_fp);
            }
        }

        // Write the line to the output file
        fputs(ptr, output_fp);

        // If the line contains a closing tag, decrease the indent level
        if (strstr(ptr, "</")) {
            indent_level--;
        }
    }

    fclose(input_fp);
    fclose(output_fp);
    printf("🎉 HTML beautification complete! 🎉\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *input_file = argv[1];
    const char *output_file = argv[2];

    beautify_html(input_file, output_file);
    
    return EXIT_SUCCESS;
}