//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

void printIndented(const char *text, int indentLevel) {
    for (int i = 0; i < indentLevel; ++i) {
        printf(" ");
    }
    printf("%s", text);
}

void beautifyHTML(const char *html) {
    int indentLevel = 0;
    int inTag = 0;
    
    for (const char *p = html; *p; ++p) {
        if (*p == '<') {
            if (*(p + 1) == '/') {
                // Closing tag
                if (indentLevel > 0) {
                    indentLevel -= INDENT_SIZE;
                }
                printIndented(p, indentLevel);
                inTag = 1;
            } else {
                // Opening tag
                printIndented(p, indentLevel);
                if (strncmp(p, "<br", 3) != 0 && strncmp(p, "<img", 4) != 0) {
                    indentLevel += INDENT_SIZE;
                }
                inTag = 1;
            }
            while (*p != '>') {
                putchar(*p);
                p++;
            }
            putchar('>');
            if (*(p + 1) != '<') {
                putchar('\n');
            }
        } else if (*p == '>') {
            // Just a closing of tag
            inTag = 0;
            putchar(*p);
            if (*(p + 1) != '\0' && *(p + 1) != '<') {
                putchar('\n');
            }
        } else {
            // Regular text
            if (!inTag) {
                putchar(*p);
            }
        }
    }
}

int main() {
    char html[BUFFER_SIZE];

    printf("Enter HTML to beautify (end input with EOF):\n");
    if (fgets(html, BUFFER_SIZE, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove trailing newline from input
    size_t len = strlen(html);
    if (len > 0 && html[len - 1] == '\n') {
        html[len - 1] = '\0';
    }

    printf("\nBeautified HTML:\n");
    beautifyHTML(html);
    
    return EXIT_SUCCESS;
}