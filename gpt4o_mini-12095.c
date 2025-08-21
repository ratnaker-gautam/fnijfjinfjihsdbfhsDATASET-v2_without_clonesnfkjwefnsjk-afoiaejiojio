//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1024
#define INDENT_SIZE 4

void beautify_html(const char *input, char *output) {
    int in_tag = 0;
    int indentation_level = 0;
    const char *p = input;
    char *q = output;

    while (*p) {
        if (*p == '<') {
            if (p[1] != '/') {
                // Opening tag
                if (in_tag) {
                    *q++ = '\n';
                }
                for (int i = 0; i < indentation_level * INDENT_SIZE; i++) {
                    *q++ = ' ';
                }
                in_tag = 1;
                while (*p && *p != '>') {
                    *q++ = *p++;
                }
                *q++ = *p++;
                if (!strncmp(q - 2, "/>", 2)) { // Self-closing tag
                    in_tag = 0;
                }
                if (*p == '<' && *(p + 1) == '/') {
                    // Closing tag
                    indentation_level--;
                }
            } else {
                // Closing tag
                if (in_tag) {
                    *q++ = '\n';
                }
                indentation_level--;
                for (int i = 0; i < indentation_level * INDENT_SIZE; i++) {
                    *q++ = ' ';
                }
                in_tag = 1;
                while (*p && *p != '>') {
                    *q++ = *p++;
                }
                *q++ = *p++;
            }
        } else if (isspace(*p)) {
            // Skip spaces outside tags
            if (in_tag) {
                *q++ = ' ';
            }
            p++;
        } else {
            // Normal text
            if (!in_tag && (p != input && *(p-1) != '\n')) {
                *q++ = '\n';
                for (int i = 0; i < indentation_level * INDENT_SIZE; i++) {
                    *q++ = ' ';
                }
            }
            in_tag = 0;
            *q++ = *p++;
        }
    }
    *q = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_SIZE];
    char output[MAX_SIZE * 2]; // Output buffer has to be larger to accommodate the prettified HTML

    printf("Enter HTML code (max %d characters, end with a newline):\n", MAX_SIZE - 1);
    
    if (fgets(input, MAX_SIZE, stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return 1;
    }

    beautify_html(input, output);
    
    printf("\nBeautified HTML:\n%s\n", output);
    
    return 0;
}