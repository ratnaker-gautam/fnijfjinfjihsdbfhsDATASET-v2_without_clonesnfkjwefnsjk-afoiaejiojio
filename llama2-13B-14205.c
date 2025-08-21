//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_SIZE 4

void recurse_beautify(char *html, int depth);
void print_html(char *html);

int main() {
    char *html = "<html><body><p>This is a paragraph of text.</p><ul><li>This is the first list item.</li><li>This is the second list item.</li></ul></body></html>";
    recurse_beautify(html, 0);
    return 0;
}

void recurse_beautify(char *html, int depth) {
    int i, j;
    char *token;

    // Check for empty strings
    if (html == NULL || *html == '\0') return;

    // Count the number of tabs
    int tab_count = 0;
    for (i = 0; html[i] != '\0'; i++) {
        if (html[i] == '\t') tab_count++;
    }

    // Beautify the HTML
    for (i = 0; html[i] != '\0'; i++) {
        if (html[i] == '\t') {
            // Replace tabs with spaces
            html[i] = ' ';
            for (j = 0; j < tab_count; j++) {
                html[i + j] = ' ';
            }
        } else if (html[i] == '<') {
            // Recursively beautify the element
            recurse_beautify(html + i, depth + 1);
        }
    }

    // Print the beautified HTML
    print_html(html);
}

void print_html(char *html) {
    int i;
    for (i = 0; html[i] != '\0'; i++) {
        if (html[i] == '<') {
            printf("&lt;");
        } else if (html[i] == '&') {
            printf("&amp;");
        } else {
            printf("%c", html[i]);
        }
    }
    printf("\n");
}