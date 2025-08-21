//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
/*
 * HTML Beautifier Example Program
 *
 * This program takes an HTML file as input and
 * outputs a beautified version of the HTML code.
 *
 * The program uses a dynamic style, meaning that it
 * can handle any valid HTML code without any
 * pre-defined structure.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INDENT_SIZE 2
#define MAX_LINE_LEN 100

void print_indentation(int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        printf(" ");
    }
}

void print_newline() {
    printf("\n");
}

void print_tag(char *tag_name, int indent_level) {
    print_indentation(indent_level);
    printf("<%s>\n", tag_name);
}

void print_end_tag(char *tag_name, int indent_level) {
    print_indentation(indent_level);
    printf("</%s>\n", tag_name);
}

void print_text(char *text, int indent_level) {
    print_indentation(indent_level);
    printf("%s\n", text);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LEN];
    int indent_level = 0;
    int is_tag = 0;
    char *tag_name = NULL;

    while (fgets(line, MAX_LINE_LEN, fp)) {
        if (line[0] == '<') {
            is_tag = 1;
            tag_name = strtok(line, " ");
        } else if (line[0] == '>') {
            is_tag = 0;
        } else if (line[0] == '\n') {
            print_newline();
            continue;
        } else {
            print_text(line, indent_level);
            continue;
        }

        if (is_tag) {
            if (line[1] == '/') {
                print_end_tag(tag_name, indent_level);
            } else {
                print_tag(tag_name, indent_level);
            }
            indent_level += INDENT_SIZE;
        } else {
            print_end_tag(tag_name, indent_level);
            indent_level -= INDENT_SIZE;
        }
    }

    fclose(fp);
    return 0;
}