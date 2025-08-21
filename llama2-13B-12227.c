//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_DEPTH 5
#define INDENT_SIZE 4

void recurse_beautify(char *html, int depth) {
    if (depth >= MAX_DEPTH) return; // prevent infinite recursion

    // remove unnecessary newlines and tabs
    char *new_html = html;
    while (isspace((unsigned char)new_html[0])) {
        new_html++;
    }
    while (isspace((unsigned char)new_html[strlen(new_html) - 1])) {
        new_html[strlen(new_html) - 1] = '\0';
    }

    // handle headings
    if (strncmp(new_html, "<head", 5) == 0) {
        new_html += 5;
        while (isspace((unsigned char)new_html[0])) {
            new_html++;
        }
        if (strncmp(new_html, ">", 1) == 0) {
            new_html++;
            while (isspace((unsigned char)new_html[0])) {
                new_html++;
            }
            recurse_beautify(new_html, depth + 1);
            new_html = strchr(new_html, '<') + 1;
        }
    }

    // handle paragraphs
    else if (strncmp(new_html, "<p", 2) == 0) {
        new_html += 2;
        while (isspace((unsigned char)new_html[0])) {
            new_html++;
        }
        if (strncmp(new_html, ">", 1) == 0) {
            new_html++;
            while (isspace((unsigned char)new_html[0])) {
                new_html++;
            }
            recurse_beautify(new_html, depth + 1);
            new_html = strchr(new_html, '<') + 1;
        }
    }

    // handle list items
    else if (strncmp(new_html, "<li", 3) == 0) {
        new_html += 3;
        while (isspace((unsigned char)new_html[0])) {
            new_html++;
        }
        if (strncmp(new_html, ">", 1) == 0) {
            new_html++;
            while (isspace((unsigned char)new_html[0])) {
                new_html++;
            }
            recurse_beautify(new_html, depth + 1);
            new_html = strchr(new_html, '<') + 1;
        }
    }

    // handle empty tags
    else if (strncmp(new_html, "<", 1) == 0) {
        new_html++;
        while (isspace((unsigned char)new_html[0])) {
            new_html++;
        }
        if (strncmp(new_html, "/>", 2) == 0) {
            new_html += 2;
        } else {
            recurse_beautify(new_html, depth + 1);
        }
    }

    // handle attributes
    else {
        char *attribute = strchr(new_html, ' ');
        if (attribute != NULL) {
            *attribute = '\0';
            recurse_beautify(new_html, depth + 1);
            new_html = attribute + 1;
        }
    }

    // add indentation
    for (int i = 0; i < depth * INDENT_SIZE; i++) {
        new_html = (char *)realloc(new_html, strlen(new_html) + INDENT_SIZE);
        new_html[0] = ' ';
        new_html[INDENT_SIZE] = '\0';
    }
}

int main() {
    char *html = "<html><head><title>Beautified HTML</title><body><p>This is a paragraph of text.</p><ul><li>This is a list item.</li></ul></body></html>";
    recurse_beautify(html, 0);
    printf("%s\n", html);
    return 0;
}