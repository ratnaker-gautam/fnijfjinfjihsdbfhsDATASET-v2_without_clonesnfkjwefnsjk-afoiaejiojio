//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_HTML_TAG_LENGTH 256

void beautify_html(FILE *input, FILE *output);
void process_line(char *line, FILE *output, int *indent_level);
void print_indent(FILE *output, int indent_level);
bool is_start_tag(const char *tag);
bool is_end_tag(const char *tag);
bool is_self_closing_tag(const char *tag);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output = fopen(argv[2], "w");
    if (output == NULL) {
        fclose(input);
        perror("Error opening output file");
        return EXIT_FAILURE;
    }

    beautify_html(input, output);

    fclose(input);
    fclose(output);
    return EXIT_SUCCESS;
}

void beautify_html(FILE *input, FILE *output) {
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input)) {
        process_line(line, output, &indent_level);
    }
}

void process_line(char *line, FILE *output, int *indent_level) {
    char tag[MAX_HTML_TAG_LENGTH];
    bool start_tag = false, end_tag = false;

    // Search for HTML tags in the line
    char *ptr = line;
    while ((ptr = strstr(ptr, "<")) != NULL) {
        // Capturing tag
        int i = 0;
        while (*ptr != '>' && *ptr != '\0' && i < MAX_HTML_TAG_LENGTH - 1) {
            tag[i++] = *ptr++;
        }
        if (*ptr == '>') {
            tag[i++] = *ptr++;
            tag[i] = '\0';

            start_tag = is_start_tag(tag);
            end_tag = is_end_tag(tag);

            if (end_tag && *indent_level > 0) {
                (*indent_level)--;
            }
            print_indent(output, *indent_level);
            fprintf(output, "%s\n", tag);
            if (start_tag && !is_self_closing_tag(tag)) {
                (*indent_level)++;
            }
        }
        ptr++;
    }
}

void print_indent(FILE *output, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        fputs("    ", output); // 4 spaces for indent
    }
}

bool is_start_tag(const char *tag) {
    return tag[1] != '/' && tag[0] == '<' && tag[strlen(tag) - 2] != '/';
}

bool is_end_tag(const char *tag) {
    return tag[1] == '/';
}

bool is_self_closing_tag(const char *tag) {
    return strstr(tag, "/>") != NULL;
}