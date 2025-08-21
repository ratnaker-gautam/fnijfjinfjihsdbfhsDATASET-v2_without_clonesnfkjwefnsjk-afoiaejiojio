//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 4

void beautify_html(const char *input_file, const char *output_file) {
    FILE *in_fp = fopen(input_file, "r");
    if (in_fp == NULL) {
        fprintf(stderr, "Error: Cannot open input file %s\n", input_file);
        exit(EXIT_FAILURE);
    }

    FILE *out_fp = fopen(output_file, "w");
    if (out_fp == NULL) {
        fprintf(stderr, "Error: Cannot open output file %s\n", output_file);
        fclose(in_fp);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int is_closing_tag;

    while (fgets(line, MAX_LINE_LENGTH, in_fp)) {
        char *ptr = line;
        // Determine if it's a closing tag or an opening tag
        is_closing_tag = (line[0] == '<' && line[1] == '/');

        // If it's a closing tag, reduce indentation level first
        if (is_closing_tag) {
            indent_level--;
        }

        // Indent the current line
        for (int i = 0; i < indent_level; i++) {
            fputs(" ", out_fp);  // Write spaces for indentation
        }

        fputs(line, out_fp);  // Write the current line to output file

        // Check if the line contains an opening tag but not a self-closing one
        if (line[0] == '<' && line[1] != '/' && !strstr(line, "/>")) {
            indent_level++;
        }
    }

    fclose(in_fp);
    fclose(out_fp);
}

void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s <input_html_file> <output_html_file>\n", prog_name);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1], argv[2]);
    printf("HTML beautification complete! Output written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}