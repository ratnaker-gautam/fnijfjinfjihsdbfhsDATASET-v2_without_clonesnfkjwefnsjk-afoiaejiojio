//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 4

void html_beautify(char *input) {
    char *output = malloc(strlen(input) * 2);
    char *line = output;
    char *prev_line = NULL;
    char *cur_line = input;
    int indent = 0;

    while (*cur_line != '\0') {
        if (*cur_line == '<') {
            // Start of tag
            prev_line = line;
            line = line + 1;
            while (*line != '>') {
                if (*line == ' ' || *line == '\t') {
                    // Indent the line
                    while (*line == ' ' || *line == '\t') {
                        *line++ = ' ';
                    }
                    indent++;
                } else {
                    // End of indentation
                    while (indent > 0) {
                        *line++ = ' ';
                        indent--;
                    }
                }
                line++;
            }
            *line++ = '>';
            // Add a newline after the tag
            *line++ = '\n';
        } else if (*cur_line == '>') {
            // End of tag
            *line++ = '\n';
        } else {
            // Add the character to the line
            *line++ = *cur_line++;
        }
    }
    // Add a final newline
    *line++ = '\n';

    // Trim the trailing whitespace
    while (line > output && isspace((unsigned char)*line)) {
        line--;
    }
    *line = '\0';

    printf("%s\n", output);
    free(output);
}

int main() {
    char input[] = "<html><body><p>This is a paragraph of text</p><ul><li>This is a list item</li></ul></body></html>";
    html_beautify(input);
    return 0;
}