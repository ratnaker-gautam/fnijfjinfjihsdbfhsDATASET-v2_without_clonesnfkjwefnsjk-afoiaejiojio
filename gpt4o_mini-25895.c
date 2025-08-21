//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

void beautify_html(const char *input, const char *output);
void process_line(char *line, FILE *output_file, int *indent_level);
bool is_closing_tag(const char *line);
bool is_opening_tag(const char *line);
void indent(FILE *output_file, int level);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input-html-file> <output-html-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);
    
    printf("HTML beautification complete. Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}

void beautify_html(const char *input, const char *output) {
    FILE *input_file = fopen(input, "r");
    if (!input_file) {
        fprintf(stderr, "Could not open input file: %s\n", input);
        exit(EXIT_FAILURE);
    }

    FILE *output_file = fopen(output, "w");
    if (!output_file) {
        fclose(input_file);
        fprintf(stderr, "Could not open output file: %s\n", output);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    while (fgets(line, sizeof(line), input_file)) {
        process_line(line, output_file, &indent_level);
    }

    fclose(input_file);
    fclose(output_file);
}

void process_line(char *line, FILE *output_file, int *indent_level) {
    // Handle closing tags
    if (is_closing_tag(line)) {
        (*indent_level)--;
    }

    indent(output_file, *indent_level);
    fputs(line, output_file);
    
    // Handle opening tags
    if (is_opening_tag(line)) {
        (*indent_level)++;
    }
}

bool is_closing_tag(const char *line) {
    return strstr(line, "</") != NULL && strstr(line, ">") != NULL;
}

bool is_opening_tag(const char *line) {
    return strstr(line, "<") != NULL && !is_closing_tag(line) && strstr(line, ">") != NULL;
}

void indent(FILE *output_file, int level) {
    for (int i = 0; i < level * INDENT_SIZE; i++) {
        fputc(' ', output_file);
    }
}