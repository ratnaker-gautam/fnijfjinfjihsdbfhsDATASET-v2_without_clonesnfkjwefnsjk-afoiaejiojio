//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024

void beautify_html(char *input_filename, char *output_filename);
void add_indentation(char *line, int indent_level);
bool is_opening_tag(char *line);
bool is_closing_tag(char *line);
int get_tag_level(char *line, int level);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file.html> <output_file.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);
    return EXIT_SUCCESS;
}

void beautify_html(char *input_filename, char *output_filename) {
    FILE *input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open input file %s\n", input_filename);
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error: Could not open output file %s\n", output_filename);
        fclose(input_file);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    bool new_line = true;

    while (fgets(line, sizeof(line), input_file) != NULL) {
        if (line[0] == '\0') continue; // Skip empty lines

        if (new_line) {
            add_indentation(line, indent_level);
            new_line = false;
        }

        fputs(line, output_file);

        if (is_opening_tag(line)) {
            indent_level++;
            new_line = true;
        } else if (is_closing_tag(line)) {
            indent_level--;
            if (indent_level < 0) indent_level = 0; // Prevent negative indentation
            new_line = true;
        }

        // If the line does not end with a closing tag, set new line to true
        if (!is_opening_tag(line) && !is_closing_tag(line) && !strchr(line, '>')) {
            new_line = true;
        }
    }

    fclose(input_file);
    fclose(output_file);
    printf("HTML beautification complete: %s\n", output_filename);
}

void add_indentation(char *line, int indent_level) {
    // Generate indentation based on the indent level
    for (int i = 0; i < indent_level; i++) {
        printf("    "); // 4 spaces indentation
    }
}

bool is_opening_tag(char *line) {
    return (strstr(line, "<") && !strstr(line, "/>") && !(line[0] == '<' && line[1] == '/'));
}

bool is_closing_tag(char *line) {
    return (strstr(line, "</") != NULL);
}

int get_tag_level(char *line, int level) {
    if (is_opening_tag(line)) {
        return level + 1;
    } else if (is_closing_tag(line)) {
        return level - 1;
    }
    return level;
}