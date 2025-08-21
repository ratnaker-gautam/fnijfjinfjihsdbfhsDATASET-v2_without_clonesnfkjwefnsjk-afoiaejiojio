//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUF 1024

void beautify_html(const char *src, char *dest) {
    int indent = 0; // Current indentation level
    int in_tag = 0; // Flag to indicate if we're inside a tag
    const char *ptr = src;
    char *out_ptr = dest;

    while (*ptr) {
        if (*ptr == '<') {
            if (*(ptr + 1) == '/') { // Closing tag
                indent--;
                out_ptr += sprintf(out_ptr, "\n%*s", indent * 4, "");
            } else if (*(ptr + 1) != '!' && *(ptr + 1) != '?') { // Not a comment or declaration
                out_ptr += sprintf(out_ptr, "\n%*s", indent * 4, "");
                indent++;
            }
            in_tag = 1; // We're in a tag
        } else if (*ptr == '>') {
            in_tag = 0; // We're no longer in a tag
        }

        *out_ptr++ = *ptr++; // Copy character
    }
    *out_ptr = '\0'; // Null-terminate output string
}

void load_file(const char *filename, char *content) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error opening file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    size_t read_size = fread(content, sizeof(char), MAX_BUF - 1, file);
    content[read_size] = '\0'; // Null-terminate the string
    fclose(file);
}

void save_file(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error opening file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fprintf(file, "%s", content);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *input_file = argv[1];
    char *output_file = argv[2];

    char html_content[MAX_BUF] = {0};
    char beautified_content[MAX_BUF] = {0};

    printf("Loading HTML content from %s...\n", input_file);
    load_file(input_file, html_content);

    printf("Beautifying HTML content...\n");
    beautify_html(html_content, beautified_content);

    printf("Saving beautified content to %s...\n", output_file);
    save_file(output_file, beautified_content);

    printf("HTML beautification complete!\n");
    return EXIT_SUCCESS;
}