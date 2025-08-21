//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024
#define INDENT_SIZE 4

typedef struct {
    char *data;
    int level;
} Indent;

void trim_newline(char *line) {
    char *pos;
    if ((pos = strchr(line, '\n')) != NULL) {
        *pos = '\0';
    }
}

void indent_line(char *line, Indent *indent) {
    for (int i = 0; i < indent->level * INDENT_SIZE; i++) {
        putchar(' ');
    }
    puts(line);
}

void beautify_html(FILE *fp) {
    Indent indent = {NULL, 0};
    char line[MAX_LINE];
    int inside_tag = 0, closing_tag = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        trim_newline(line);
        
        // Check for opening or closing tags
        if (strchr(line, '<')) {
            inside_tag = 1;
            if (line[1] == '/') {
                closing_tag = 1;
            } else if (line[1] != '!') {
                closing_tag = 0;
                indent.level++;
            }

            indent_line(line, &indent);

            if (closing_tag || strstr(line, "/>")) {
                indent.level--;
            }
        } else if (inside_tag && !closing_tag) {
            indent_line(line, &indent);
            inside_tag = 0;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    beautify_html(file);

    fclose(file);
    return EXIT_SUCCESS;
}