//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

void beautify_line(char *line, FILE *output);
void add_indentation(int level, FILE *output);
bool is_whitespace(char c);
void trim_whitespace(char *line);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        fprintf(stderr, "Error: Could not open file %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen("output.html", "w");
    if (!output_file) {
        fprintf(stderr, "Error: Could not create output file.\n");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), input_file)) {
        trim_whitespace(line);
        
        if (strstr(line, "<!DOCTYPE") != NULL || strstr(line, "<html>") != NULL) {
            beautify_line(line, output_file);
            indent_level++;
        } else if (strstr(line, "</html>") != NULL) {
            indent_level--;
            beautify_line(line, output_file);
        } else if (strstr(line, "<") != NULL && strstr(line, "</") == NULL) {
            beautify_line(line, output_file);
            indent_level++;
        } else if (strstr(line, "</") != NULL) {
            indent_level--;
            beautify_line(line, output_file);
        } else {
            beautify_line(line, output_file);
        }
    }

    fclose(input_file);
    fclose(output_file);

    printf("HTML beautification completed. Output saved in output.html\n");
    return EXIT_SUCCESS;
}

void beautify_line(char *line, FILE *output) {
    static int level = 0;

    if (strstr(line, "</")) {
        level--;
        add_indentation(level, output);
        fprintf(output, "%s\n", line);
        level--;
    } else {
        add_indentation(level, output);
        fprintf(output, "%s\n", line);
        if (strstr(line, "<") && strstr(line, "/") == NULL && strstr(line, "/>") == NULL) {
            level++;
        }
    }
}

void add_indentation(int level, FILE *output) {
    for (int i = 0; i < level * INDENT_SIZE; i++) {
        fputc(' ', output);
    }
}

bool is_whitespace(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

void trim_whitespace(char *line) {
    char *end;

    while (is_whitespace((unsigned char)*line)) line++;

    if (*line == 0) return;

    end = line + strlen(line) - 1;
    while (end > line && is_whitespace((unsigned char)*end)) end--;

    *(end + 1) = 0;
}