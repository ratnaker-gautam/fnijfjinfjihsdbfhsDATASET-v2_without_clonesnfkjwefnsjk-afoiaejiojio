//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 100

void beautify_html(const char *input, const char *output);
void process_line(char *line, FILE *fout, int *indent_level);
bool is_closing_tag(char *line);
bool is_opening_tag(char *line);
void adjust_indent(int *indent_level, bool increase);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return 1;
    }

    beautify_html(argv[1], argv[2]);
    return 0;
}

void beautify_html(const char *input, const char *output) {
    FILE *fin = fopen(input, "r");
    if (!fin) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    FILE *fout = fopen(output, "w");
    if (!fout) {
        perror("Error opening output file");
        fclose(fin);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;

    while (fgets(line, sizeof(line), fin)) {
        bool is_closing = is_closing_tag(line);
        bool is_opening = is_opening_tag(line);

        if (is_closing) {
            adjust_indent(&indent_level, false);
        }

        // Print current indentation
        for (int i = 0; i < indent_level; i++) {
            fprintf(fout, "\t");
        }

        // Write the line
        fprintf(fout, "%s", line);

        if (is_opening && !is_closing) {
            adjust_indent(&indent_level, true);
        }
    }

    fclose(fin);
    fclose(fout);
}

bool is_closing_tag(char *line) {
    return line[0] == '<' && line[1] == '/';
}

bool is_opening_tag(char *line) {
    return line[0] == '<' && line[1] != '/' && line[1] != '!';
}

void adjust_indent(int *indent_level, bool increase) {
    if (increase) {
        if (*indent_level < MAX_INDENT) {
            (*indent_level)++;
        }
    } else {
        if (*indent_level > 0) {
            (*indent_level)--;
        }
    }
}