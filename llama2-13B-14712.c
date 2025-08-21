//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 80
#define MAX_INDENT 4

void html_beautify(char *input) {
    char *line, *token, *next;
    int i, j, indent = 0;

    // Tokenize the input string
    line = strtok(input, " ");
    while (line != NULL && line[0] != '\0') {
        // Check if the current line is a tag
        if (strncmp(line, "<", 1) == 0) {
            // Count the number of spaces before the tag
            i = 0;
            while (line[i] != ' ') {
                i++;
            }

            // Indent the line according to the number of spaces
            for (j = 0; j < indent; j++) {
                putchar(' ');
            }

            // Output the tag
            printf("<%s", line + i);
            indent++;
        } else {
            // Check if the current line is a closing tag
            if (strncmp(line, "</", 1) == 0) {
                // Decrease the indent level
                indent--;

                // Output the closing tag
                printf("</%s", line + 2);
            } else {
                // Output the text content
                for (j = 0; line[j] != ' ' && line[j] != '\0'; j++) {
                    putchar(line[j]);
                }
            }
        }

        // Get the next line
        line = strtok(NULL, " ");
    }

    // Output the final newline
    putchar('\n');
}

int main() {
    char input[] = "<html><body><p>This is a sample paragraph.</p><ul><li>Item 1</li><li>Item 2</li></ul></body></html>";

    html_beautify(input);

    return 0;
}