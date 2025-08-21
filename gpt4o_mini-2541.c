//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some constants for the HTML beautifier
#define MAX_LINE_LENGTH 1024
#define MAX_INDENTATION 10

// Function prototypes
void beautify_html(const char *input_file, const char *output_file);
void add_indentation(FILE *output, int indent_level);
int is_closing_tag(const char *tag);
int is_self_closing_tag(const char *tag);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return 1;
    }

    beautify_html(argv[1], argv[2]);
    return 0;
}

void beautify_html(const char *input_file, const char *output_file) {
    FILE *input = fopen(input_file, "r");
    if (!input) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *output = fopen(output_file, "w");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input)) {
        char *ptr = line;
        
        // Process line to add indentation based on tags
        while (*ptr) {
            // Check for opening tags
            if (*ptr == '<') {
                char tag[MAX_LINE_LENGTH] = {0};
                int i = 0;

                // Capture the tag
                while (*ptr && *ptr != '>' && i < MAX_LINE_LENGTH - 1) {
                    tag[i++] = *ptr++;
                }
                if (*ptr == '>') {
                    tag[i++] = *ptr++;
                    tag[i] = '\0';

                    // Write the opening tag with indentation
                    if (!is_closing_tag(tag) && !is_self_closing_tag(tag)) {
                        add_indentation(output, indent_level);
                        fprintf(output, "%s\n", tag);
                        indent_level++;
                    } else if (is_closing_tag(tag)) {
                        indent_level--;
                        add_indentation(output, indent_level);
                        fprintf(output, "%s\n", tag);
                    }
                }
            } else {
                // Print other content
                add_indentation(output, indent_level);
                while (*ptr && *ptr != '<') {
                    fputc(*ptr++, output);
                }
                fputc('\n', output);
            }
        }
    }

    fclose(input);
    fclose(output);
}

void add_indentation(FILE *output, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        fprintf(output, "  ");  // Each indentation is 2 spaces
    }
}

int is_closing_tag(const char *tag) {
    return tag[1] == '/';
}

int is_self_closing_tag(const char *tag) {
    return tag[strlen(tag) - 2] == '/';
}