//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: light-weight
/*
 * HTML beautifier example program
 *
 * Usage: html_beautifier <input_file> <output_file>
 *
 * The program reads the HTML file from the input_file and
 * writes the beautified HTML to the output_file.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INDENT_SPACES 2

void indent(FILE *out, int level) {
    int i;
    for (i = 0; i < level; i++) {
        fprintf(out, " ");
    }
}

void beautify(FILE *in, FILE *out) {
    char line[1024];
    int level = 0;
    while (fgets(line, sizeof(line), in)) {
        char *tag = strtok(line, ">");
        if (tag != NULL) {
            if (strcmp(tag, "</") == 0) {
                level--;
            } else if (strcmp(tag, "<") == 0) {
                level++;
            }
        }
        indent(out, level * INDENT_SPACES);
        fputs(line, out);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: html_beautifier <input_file> <output_file>\n");
        return 1;
    }
    FILE *in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "Failed to open input file %s\n", argv[1]);
        return 1;
    }
    FILE *out = fopen(argv[2], "w");
    if (out == NULL) {
        fprintf(stderr, "Failed to open output file %s\n", argv[2]);
        fclose(in);
        return 1;
    }
    beautify(in, out);
    fclose(in);
    fclose(out);
    return 0;
}