//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

void indent(FILE *output, int level) {
    for (int i = 0; i < level * INDENT_SIZE; i++) {
        fputc(' ', output);
    }
}

int is_tag_open(const char *tag) {
    return tag[0] != '/' && tag[strlen(tag) - 1] != '/';
}

int is_tag_close(const char *tag) {
    return tag[0] == '/';
}

int is_self_closing(const char *tag) {
    return tag[strlen(tag) - 1] == '/';
}

void beautify_html(FILE *input, FILE *output) {
    char buffer[BUFFER_SIZE];
    int indent_level = 0;
    int is_inside_tag = 0;

    while (fgets(buffer, sizeof(buffer), input)) {
        char *ptr = buffer;
        while (*ptr) {
            if (*ptr == '<') {
                if (is_inside_tag) {
                    fputc('\n', output);
                    indent(output, indent_level);
                }
                is_inside_tag = 1;

                // Find the end of the tag
                char *end_tag = strchr(ptr, '>');
                if (end_tag) {
                    *end_tag = '\0'; // Remove '>'
                    fputs(ptr, output);
                    *end_tag = '>'; // Restore '>'
                    ptr = end_tag + 1;

                    // Determine tag type and adjust indent level
                    if (is_tag_open(ptr + 1)) {
                        indent_level++;
                    } else if (is_tag_close(ptr + 1)) {
                        indent_level--;
                    }
                } else {
                    fputs(ptr, output);
                    break; // Broken tag
                }
            } else {
                // Print characters until the next '<'
                char *next_tag = strchr(ptr, '<');
                if (next_tag) {
                    int length = next_tag - ptr;
                    fwrite(ptr, 1, length, output);
                    ptr = next_tag; // Move ptr to the next tag
                } else {
                    fputs(ptr, output);
                    break; // No more tags, flush remaining chars
                }
            }
        }
        fputc('\n', output); // New line after processing a whole line
        is_inside_tag = 0; // Reset tag state
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input.html> <output.html>\n", argv[0]);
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

    printf("HTML beautification completed successfully.\n");
    return EXIT_SUCCESS;
}