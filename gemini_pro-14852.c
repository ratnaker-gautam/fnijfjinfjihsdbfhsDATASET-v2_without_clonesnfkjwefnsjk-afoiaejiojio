//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main() {
    char line[MAX_LINE_LENGTH];
    int indentLevel = 0;
    int inTag = 0;
    int inComment = 0;

    while (fgets(line, MAX_LINE_LENGTH, stdin)) {
        // Remove leading whitespace
        int i = 0;
        while (line[i] == ' ' || line[i] == '\t') {
            i++;
        }
        memmove(line, line + i, strlen(line) - i + 1);

        // Check if we're in a comment
        if (strstr(line, "<!--")) {
            inComment = 1;
        }
        if (strstr(line, "-->")) {
            inComment = 0;
        }

        // Check if we're in a tag
        if (line[0] == '<') {
            inTag = 1;
        }
        if (line[0] == '>' || line[0] == '/') {
            inTag = 0;
        }

        // Indent or outdent the line
        if (!inComment && !inTag) {
            for (i = 0; i < indentLevel; i++) {
                printf("    ");
            }
        }

        // Print the line
        printf("%s", line);

        // Adjust the indent level
        if (!inComment && !inTag) {
            if (strstr(line, "{")) {
                indentLevel++;
            } else if (strstr(line, "}")) {
                indentLevel--;
            }
        }
    }

    return 0;
}