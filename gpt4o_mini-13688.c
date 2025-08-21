//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT_LEVEL 10

void beautify_html(const char *html, int indent_level, FILE *output_file);

void print_indents(int level, FILE *output_file) {
    for (int i = 0; i < level; i++) {
        fprintf(output_file, "\t"); // Use a tab for indentation
    }
}

void beautify_html_recursive(const char *html, int *index, int indent_level, FILE *output_file) {
    while (html[*index] != '\0') {
        if (html[*index] == '<') {
            // Print indent
            print_indents(indent_level, output_file);

            // Check if it's a closing tag
            if (html[*index + 1] == '/') {
                indent_level -= 1; // Go back on indent level when closing tag
            }

            while (html[*index] != '>' && html[*index] != '\0') {
                fputc(html[*index], output_file);
                (*index)++;
            }
            fputc('>', output_file);
            (*index)++;
            
            if (html[*index - 2] != '/' && html[*index - 3] != '/') {
                indent_level += 1; // Increase indent for opening tags, except self-closing
            }
            fprintf(output_file, "\n"); // New line after tag
            
        } else if (!isspace(html[*index])) {
            // Print text content
            while (html[*index] != '<' && html[*index] != '\0') {
                fputc(html[*index], output_file);
                (*index)++;
            }
            fprintf(output_file, "\n"); // New line after text
        } else {
            (*index)++; // Skip whitespaces
        }
    }
}

void beautify_html(const char *html, int indent_level, FILE *output_file) {
    int index = 0;
    beautify_html_recursive(html, &index, indent_level, output_file);
}

int main() {
    const char *html_input = "<html><body><h1>Title</h1><p>This is a paragraph.</p><div><span>Text <i>italic</i></span></div></body></html>";
    
    FILE *output_file = fopen("beautified_html.txt", "w");
    if (!output_file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    beautify_html(html_input, 0, output_file);

    fclose(output_file);
    printf("HTML beautification complete. Check beautified_html.txt for output.\n");

    return EXIT_SUCCESS;
}