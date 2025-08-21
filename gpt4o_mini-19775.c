//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

void indent(FILE *out, int level) {
    for (int i = 0; i < level; i++) {
        fprintf(out, "%*s", INDENT_SIZE, ""); // Indentation spaces
    }
}

void beautify_html(const char *source_file, const char *dest_file) {
    FILE *in = fopen(source_file, "r");
    if (!in) {
        perror("Could not open source file");
        exit(EXIT_FAILURE);
    }

    FILE *out = fopen(dest_file, "w");
    if (!out) {
        fclose(in);
        perror("Could not open destination file");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    int indent_level = 0;
    int inside_tag = 0;

    while (fgets(buffer, BUFFER_SIZE, in)) {
        char *ptr = buffer;

        while (*ptr) {
            if (*ptr == '<') {
                if (*(ptr + 1) == '/') {
                    indent_level--;  // Closing tag
                }
                if (inside_tag) {
                    fputc('\n', out);
                    indent(out, indent_level);
                }
                inside_tag = 1;

                fputs(ptr, out);
                if (*(ptr + 1) != '/') {
                    indent_level++;  // Opening tag
                }
                
                // Move pointer to the end of the tag
                while (*ptr != '>' && *ptr != '\0') {
                    ptr++;
                }
                if (*ptr != '\0') {
                    ptr++;  // Move past the closing '>'
                }
            } else {
                if (!inside_tag) {
                    fputc('\n', out);
                    indent(out, indent_level);
                    inside_tag = 0;
                }
                fputc(*ptr, out);
                ptr++;
            }
        }
    }

    fclose(in);
    fclose(out);
}

void display_usage(const char *program_name) {
    printf("Usage: %s <source_file.html> <dest_file.html>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);
    printf("HTML beautification complete. Output saved to %s\n", argv[2]);
    return EXIT_SUCCESS;
}