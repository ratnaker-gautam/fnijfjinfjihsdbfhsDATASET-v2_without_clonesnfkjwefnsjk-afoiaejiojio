//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function Prototypes
void beautify_html(const char* input_file, const char* output_file);
void indent_line(char* line, int indent_level);
bool is_tag_open(const char* line);
bool is_tag_close(const char* line);
int count_indent_level(const char* line);

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_html_file> <output_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);
    
    printf("HTML Beautification completed!\n");
    return EXIT_SUCCESS;
}

// Function to beautify the HTML
void beautify_html(const char* input_file, const char* output_file) {
    FILE* in = fopen(input_file, "r");
    if (!in) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE* out = fopen(output_file, "w");
    if (!out) {
        perror("Error opening output file");
        fclose(in);
        exit(EXIT_FAILURE);
    }

    char line[1024];
    int indent_level = 0;

    while (fgets(line, sizeof(line), in)) {
        // Manage indentation based on tags
        if (is_tag_close(line)) {
            indent_level--;
        }

        indent_line(line, indent_level);
        fprintf(out, "%s", line);

        if (is_tag_open(line)) {
            indent_level++;
        }
    }

    fclose(in);
    fclose(out);
}

// Function to indent a line based on the indent level
void indent_line(char* line, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        printf("\t"); // Using a tab for indentation
    }
}

// Check if the line contains an opening tag
bool is_tag_open(const char* line) {
    return (strstr(line, "<") && !strstr(line, "</") && !strstr(line, "/>"));
}

// Check if the line contains a closing tag
bool is_tag_close(const char* line) {
    return strstr(line, "</") != NULL;
}

// Counts the indentation level based on the line content
int count_indent_level(const char* line) {
    int level = 0;
    while (*line == ' ') {
        level++;
        line++;
    }
    return level / 4; // Assuming 4 spaces per indent
}