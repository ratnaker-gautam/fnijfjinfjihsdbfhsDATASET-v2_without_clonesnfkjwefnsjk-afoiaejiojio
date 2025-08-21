//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 80
#define MAX_INDENT 4

typedef struct {
    char *text;
    int len;
} line_t;

static void clean_whitespace(char *text) {
    char *ptr = text;
    while (*ptr != '\0') {
        if (*ptr == ' ' || *ptr == '\t') {
            while (*ptr == ' ' || *ptr == '\t') {
                ptr++;
            }
        } else {
            break;
        }
    }
}

static void indent(line_t *lines, int num_lines, int indent_level) {
    int i;
    for (i = 0; i < num_lines; i++) {
        line_t *line = lines + i;
        if (line->len > indent_level) {
            line->text[indent_level] = '\0';
        }
        line->text[indent_level] = ' ';
        line->len -= indent_level;
    }
}

static void remove_empty_lines(line_t *lines, int num_lines) {
    int i, j;
    for (i = 0; i < num_lines; i++) {
        line_t *line = lines + i;
        if (line->len == 0) {
            continue;
        }
        for (j = i + 1; j < num_lines; j++) {
            line_t *next_line = lines + j;
            if (next_line->len == 0) {
                break;
            }
            if (strcmp(line->text, next_line->text) == 0) {
                line->len = 0;
                next_line->len = 0;
                break;
            }
        }
    }
}

static void pretty_print(line_t *lines, int num_lines) {
    int i;
    for (i = 0; i < num_lines; i++) {
        line_t *line = lines + i;
        if (line->len > 0) {
            printf("%s%s", line->text, i == num_lines - 1 ? "" : "\n");
        }
    }
}

int main() {
    char input[] = "<html><body>Hello world!</body></html>";
    char output[1024];
    line_t *lines = calloc(10, sizeof(line_t));
    int num_lines = 1;

    // Clean whitespace
    clean_whitespace(input);

    // Tokenize into lines
    char *ptr = strtok(input, "\n");
    while (ptr != NULL && num_lines < 10) {
        lines[num_lines].text = ptr;
        lines[num_lines].len = strlen(ptr);
        num_lines++;
        ptr = strtok(NULL, "\n");
    }

    // Remove empty lines
    remove_empty_lines(lines, num_lines);

    // Indent lines
    indent(lines, num_lines, 4);

    // Pretty print
    pretty_print(lines, num_lines);

    printf("%s\n", output);

    return 0;
}