//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define TAB_SIZE 4

void indent(int level) {
    for (int i = 0; i < level; i++) {
        for (int j = 0; j < TAB_SIZE; j++)
            printf(" ");
    }
}

void beautify_html(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    int in_tag = 0;
    
    while (fgets(line, sizeof(line), file)) {
        char *pos = line;
        while (*pos) {
            if (*pos == '<') {
                in_tag = 1;
                if (pos[1] == '/') {
                    indent_level--;
                }
                indent(indent_level);
                while (*pos && *pos != '>') {
                    putchar(*pos);
                    pos++;
                }
                if (*pos == '>') {
                    putchar(*pos);
                    if (pos[-1] != '/') {
                        if (pos[1] != '/') {
                            indent_level++;
                        }
                    }
                    putchar('\n');
                }
                in_tag = 0;
            } else if (*pos == '>') {
                in_tag = 0;
                putchar(*pos);
                putchar('\n');
                indent(indent_level);
            } else {
                if (!in_tag) {
                    putchar(*pos);
                }
            }
            pos++;
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <html_file>\n", argv[0]);
        return 1;
    }
    
    beautify_html(argv[1]);
    return 0;
}