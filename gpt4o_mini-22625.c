//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENTATION 10
#define INDENTATION_SPACE "    " // 4 spaces

void process_line(char *line, FILE *output_file, int current_indent);
void indent(FILE *output_file, int indent_level);
int is_opening_tag(const char *tag);
int is_closing_tag(const char *tag);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file.html> <output_file.html>\n", argv[0]);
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

    char line[MAX_LINE_LENGTH];
    int current_indent = 0;

    while (fgets(line, sizeof(line), input_file)) {
        process_line(line, output_file, current_indent);
        // Check if line contains an opening or closing tag
        if (strchr(line, '<') != NULL) {
            char *tag_start = strchr(line, '<') + 1;
            char *tag_end = strchr(tag_start, '>');
            if (tag_end) {
                size_t tag_length = tag_end - tag_start;
                char tag[tag_length + 1];
                strncpy(tag, tag_start, tag_length);
                tag[tag_length] = '\0';

                if (is_opening_tag(tag)) {
                    current_indent++;
                }
                if (is_closing_tag(tag)) {
                    current_indent--;
                }
            }
        }
    }

    fclose(input_file);
    fclose(output_file);
    
    printf("Cyberpunk HTML Beautifier: Output created successfully!\n");
    return EXIT_SUCCESS;
}

void process_line(char *line, FILE *output_file, int current_indent) {
    if (strchr(line, '<') != NULL) {
        indent(output_file, current_indent);
        fputs(line, output_file);
    } else {
        // Handle non-tag lines
        indent(output_file, current_indent);
        char *trim_line = strtok(line, "\n");
        if (trim_line && strlen(trim_line) > 0) {
            fputs(trim_line, output_file);
            fputc('\n', output_file);
        }
    }
}

void indent(FILE *output_file, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        fputs(INDENTATION_SPACE, output_file);
    }
}

int is_opening_tag(const char *tag) {
    return tag[0] != '/' && strcmp(tag, "!DOCTYPE") != 0; // Non-closing and not doctype
}

int is_closing_tag(const char *tag) {
    return tag[0] == '/'; // Closing tag starts with '/'
}