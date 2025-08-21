//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024
#define INDENT_SIZE 4

typedef enum { false, true } bool;

typedef struct {
    char buf[BUF_SIZE];
    int indent_level;
    bool in_single_quote;
    bool in_double_quote;
} Beautifier;

void initialize(Beautifier *b) {
    memset(b->buf, 0, BUF_SIZE);
    b->indent_level = 0;
    b->in_single_quote = false;
    b->in_double_quote = false;
}

void add_indent(Beautifier *b) {
    for (int i = 0; i < b->indent_level * INDENT_SIZE; i++) {
        strncat(b->buf, " ", BUF_SIZE - strlen(b->buf) - 1);
    }
}

void beautify_line(Beautifier *b, const char *line) {
    char temp[BUF_SIZE];
    snprintf(temp, BUF_SIZE, "%s\n", line);
    int i = 0;

    while (temp[i] != '\0') {
        if (temp[i] == '\"') {
            b->in_double_quote = !b->in_double_quote;
        } else if (temp[i] == '\'') {
            b->in_single_quote = !b->in_single_quote;
        } else if (!b->in_single_quote && !b->in_double_quote) {
            // Check for open and close brackets to modify indent level
            if (temp[i] == '{') {
                add_indent(b);
                strncat(b->buf, "{\n", BUF_SIZE - strlen(b->buf) - 1);
                b->indent_level++;
                add_indent(b);
            } else if (temp[i] == '}') {
                b->indent_level--;
                add_indent(b);
                strncat(b->buf, "}\n", BUF_SIZE - strlen(b->buf) - 1);
                add_indent(b);
            } else if (temp[i] == ';') {
                strncat(b->buf, ";\n", BUF_SIZE - strlen(b->buf) - 1);
                add_indent(b);
                while (temp[i+1] == ' ' || temp[i + 1] == '\t') { // skip spaces
                    i++;
                }
                continue;
            }
        }
        strncat(b->buf, &temp[i], 1);
        i++;
    }
}

void beautify_code(const char *filename, const char *output_filename) {
    Beautifier b;
    initialize(&b);
    
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open input file");
        exit(EXIT_FAILURE);
    }
    
    FILE *output_file = fopen(output_filename, "w");
    if (!output_file) {
        perror("Could not open output file");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    char line[BUF_SIZE];
    while (fgets(line, BUF_SIZE, file)) {
        beautify_line(&b, line);
    }

    fprintf(output_file, "%s", b.buf);
    
    fclose(file);
    fclose(output_file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_code(argv[1], argv[2]);

    printf("Code beautified and written to %s\n", argv[2]);
    return EXIT_SUCCESS;
}