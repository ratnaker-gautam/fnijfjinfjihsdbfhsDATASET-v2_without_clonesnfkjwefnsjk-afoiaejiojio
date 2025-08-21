//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 4096
#define INDENT_SIZE 4

void indent(FILE *out, int level) {
    for (int i = 0; i < level; i++) {
        fprintf(out, "%*s", INDENT_SIZE, "");
    }
}

void beautify_html(const char *input_file, const char *output_file) {
    FILE *in = fopen(input_file, "r");
    if (in == NULL) {
        perror("Failed to open input file");
        exit(EXIT_FAILURE);
    }
    
    FILE *out = fopen(output_file, "w");
    if (out == NULL) {
        fclose(in);
        perror("Failed to open output file");
        exit(EXIT_FAILURE);
    }
    
    char buffer[BUFFER_SIZE];
    int indent_level = 0;
    int in_tag = 0;

    while (fgets(buffer, sizeof(buffer), in) != NULL) {
        char *line = buffer;
        char *ptr = line;
        
        while (*ptr) {
            if (*ptr == '<') {
                // We have encountered a tag
                if (*(ptr + 1) == '/') {
                    // Closing tag
                    indent_level--;
                    indent(out, indent_level);
                    while (*ptr && *ptr != '>') {
                        fputc(*ptr++, out);
                    }
                    fputc(*ptr++, out); // output the '>'
                } else {
                    // Opening tag
                    indent(out, indent_level);
                    while (*ptr && *ptr != '>') {
                        fputc(*ptr++, out);
                    }
                    fputc(*ptr++, out); // output the '>'
                    // Check if this is a self-closing tag
                    if (*(ptr - 2) == '/') {
                        // Do nothing, self-closing tag
                    } else if (*(ptr - 1) == '>') {
                        // Not a self-closing tag, so increase indent level
                        indent_level++;
                    }
                }
                in_tag = 1;
                
            } else if (*ptr == '>') {
                // End of tag
                in_tag = 0;
                fputc(*ptr++, out);
            } else {
                // Normal text handling
                if (!in_tag) {
                    if (isspace((unsigned char)*ptr)) {
                        // Convert multi-space to a single space
                        if (ptr > line && !isspace((unsigned char)*(ptr - 1))) {
                            fputc(' ', out);
                        }
                    } else {
                        fputc(*ptr++, out);
                    }
                } else {
                    fputc(*ptr++, out);
                }
            }
        }
        
        fputc('\n', out); // Newline after each line processed
    }

    fclose(in);
    fclose(out);
}

void show_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", program_name);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        show_usage(argv[0]);
    }

    beautify_html(argv[1], argv[2]);
    printf("HTML beautification complete!\n");

    return 0;
}