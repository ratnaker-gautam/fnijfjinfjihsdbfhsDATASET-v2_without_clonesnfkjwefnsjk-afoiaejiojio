//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 100

void beautify_html(FILE *source, FILE *dest) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;  // Track if we are currently in an HTML tag

    while (fgets(line, sizeof(line), source)) {
        char *ptr = line;
        while (*ptr) {
            if (*ptr == '<') {
                if (*(ptr + 1) == '/') {
                    // Closing tag
                    indent_level--;
                }
                // Print indentation
                for (int i = 0; i < indent_level; i++) {
                    fputc('\t', dest);
                }
                in_tag = 1; // We are now entering a tag
                fputc(*ptr++, dest); // Print the < character
            } 
            else if (*ptr == '>') {
                in_tag = 0; // We are now exiting a tag
                fputc(*ptr++, dest); // Print the > character
                if (*(ptr) != '\0' && *(ptr) != '<') {
                    indent_level++; // Increase indentation after tags if there's text following
                }
            } 
            else {
                if (!in_tag && (*ptr == '\n' || *ptr == '\r')) {
                    break; // End of line, break the while
                }
                fputc(*ptr++, dest); // Print the character
            }
        }
        fputc('\n', dest);  // New line after each processed line
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source.html> <destination.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *source_file = fopen(argv[1], "r");
    if (!source_file) {
        perror("Error opening source file");
        return EXIT_FAILURE;
    }

    FILE *dest_file = fopen(argv[2], "w");
    if (!dest_file) {
        perror("Error opening destination file");
        fclose(source_file);
        return EXIT_FAILURE;
    }

    beautify_html(source_file, dest_file);
    
    fclose(source_file);
    fclose(dest_file);

    printf("HTML beautified successfully!\n");
    return EXIT_SUCCESS;
}