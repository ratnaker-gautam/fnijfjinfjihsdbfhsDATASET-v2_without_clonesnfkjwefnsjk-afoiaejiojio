//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT_LEVEL 100

void beautify_html(FILE *input_file, FILE *output_file) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;
    int in_comment = 0;

    while (fgets(line, MAX_LINE_LENGTH, input_file)) {
        char *ptr = line;
        while (*ptr) {
            // Check if we are inside a tag
            if (*ptr == '<') {
                if (strncmp(ptr, "<!--", 4) == 0) {
                    in_comment = 1; // We are inside a comment
                } 
                // Check for end of comment
                if (in_comment && strncmp(ptr, "-->", 3) == 0) {
                    in_comment = 0;
                }

                // If starting a new tag
                if (!in_comment) {
                    if (*(ptr + 1) == '/') {
                        indent_level--; // Closing tag decreases indent
                    }
                    fprintf(output_file, "\n%*s", indent_level * 4, ""); // Apply indentation
                    fprintf(output_file, "%s", ptr); // Output the tag
                    in_tag = 1;

                    // Check if it's a self-closing tag
                    if (*(ptr + 1) == '/') {
                        // Don't increase indent level, it's a self-closing tag
                    } else if (*(ptr + 1) != '?') {
                        // Opening tag increases indent level for next tag
                        indent_level++;
                    }
                }
                // Move pointer to the end of the tag
                while (*ptr != '>' && *ptr) ptr++;
                if (*ptr == '>') ptr++;
            } else if (*ptr == '>' && !in_comment) {
                // If we reached the end of a tag and we just finished a tag
                fprintf(output_file, "%c", *ptr);
                in_tag = 0;
            } else {
                // Normal text - just print it
                if (!in_tag) {
                    fprintf(output_file, "%c", *ptr);
                }
                ptr++;
            }
        }
    }

    fprintf(output_file, "\n"); // Final line
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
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

    beautify_html(input_file, output_file);

    fclose(input_file);
    fclose(output_file);
    printf("HTML beautification completed successfully!\n");

    return EXIT_SUCCESS;
}