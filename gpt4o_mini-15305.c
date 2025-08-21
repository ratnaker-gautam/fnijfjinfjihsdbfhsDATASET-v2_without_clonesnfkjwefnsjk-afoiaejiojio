//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SIZE 10000

// The stage where hearts do sing
void beautifyHTML(const char *html) {
    char output[MAX_SIZE];
    int indent = 0;
    int outputIndex = 0;
    int inTag = 0;
    int i, len = strlen(html);

    for (i = 0; i < len; i++) {
        char current = html[i];

        // If it's a start of a tag
        if (current == '<') {
            if (inTag) {
                // Closing tag; reduce indentation
                indent--;
                output[outputIndex++] = '\n';
                for (int j = 0; j < indent; j++)
                    output[outputIndex++] = ' ';
            }
            inTag = 1;
            output[outputIndex++] = current;

            // Check if it's a self-closing tag
            if (html[i + 1] == '/') {
                // Do nothing; closing tag follows
            } else if (html[i + 1] == ' ') {
                // Do nothing; just a normal tag with attributes
            } else {
                // Opening tag; increase indentation
                indent++;
            }
        } else if (current == '>') {
            inTag = 0;
            output[outputIndex++] = current;
            output[outputIndex++] = '\n';
            for (int j = 0; j < indent; j++)
                output[outputIndex++] = ' ';
        } else {
            // For all text outside of tags
            if (!inTag && isspace(current) && (i==0 || output[outputIndex-1]!=' ')) {
                output[outputIndex++] = ' '; // condense whitespace
            } else if (!inTag) {
                output[outputIndex++] = current; // regular text
            } else if (inTag) {
                output[outputIndex++] = current; // text within the tag
            }
        }
    }

    output[outputIndex] = '\0'; // Terminate the string

    // Print the beautifully formatted HTML
    printf("%s", output);
}

// Fair muse of beauty, take this as our prologue
int main() {
    char inputHTML[MAX_SIZE];

    printf("Enter your HTML content (end with a line containing only 'end'):\n");

    // Read lines of HTML content, until 'end' is encountered
    size_t currentIndex = 0;
    while (1) {
        char line[256];
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "end\n") == 0) {
            break;
        }
        strcat(inputHTML, line);
    }

    // Time, thou art fleeting—display the beautified output
    beautifyHTML(inputHTML);

    return 0;
}