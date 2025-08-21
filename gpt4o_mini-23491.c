//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT   100

void beautify_html(char *line, int indent_level) {
    char indent[MAX_INDENT + 1];
    memset(indent, ' ', indent_level);
    indent[indent_level] = '\0';

    int in_tag = 0; // Flag to track if we are inside a tag
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == '<') {
            if (line[i + 1] == '/') {
                indent_level -= 2; // Decrease indent level on closing tag
                if (indent_level < 0) indent_level = 0; // Don't go negative
            }
            in_tag = 1; // We're now in a tag
            printf("%s<", indent);
            putchar(line[i++]);
            while (line[i] && line[i] != '>') {
                putchar(line[i++]);
            }
            putchar(line[i]); // Print '>'
            if (line[i + 1] != '\0' && line[i + 1] != '\n') {
                printf("\n");
            }
            if (line[i - 1] != '/') { // If not a self-closing tag
                indent_level += 2; // Increase indent level after opening tag
            }
        } else if (line[i] == '>') {
            in_tag = 0; // Exiting a tag
            putchar(line[i]);
            if (line[i + 1] != '\0' && line[i + 1] != '\n') {
                printf("\n");
            }
        } else {
            if (!in_tag && isspace(line[i])) {
                continue; // Ignore spaces outside of tags
            }
            printf("%s%c", indent, line[i]);
        }
    }
    printf("\n");
}

int main() {
    char line[MAX_LINE_LENGTH];
    printf("Enter your HTML code (Ctrl+D to end input):\n");

    while (fgets(line, sizeof(line), stdin)) {
        beautify_html(line, 0); // Start indentation at 0
    }

    return 0;
}