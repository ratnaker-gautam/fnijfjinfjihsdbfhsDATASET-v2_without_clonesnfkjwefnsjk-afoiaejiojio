//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define INDENT_SIZE 4

void beautifyHTML(const char *rawHTML);
void printIndented(const char *line, int indentLevel);
void processTag(const char *tag, int *indentLevel, int *newlineFlag);

int main() {
    char rawHTML[MAX_LINE_LENGTH * 10];

    printf("=== Futuristic HTML Beautifier ===\n");
    printf("Enter HTML code (CTRL+D to end input):\n");

    // Reading multi-line HTML input
    size_t inputLength = 0;
    while (fgets(rawHTML + inputLength, MAX_LINE_LENGTH, stdin) != NULL) {
        inputLength += strlen(rawHTML + inputLength);
    }

    // Begin beautifying the input HTML
    beautifyHTML(rawHTML);
    
    return 0;
}

void beautifyHTML(const char *rawHTML) {
    char buffer[MAX_LINE_LENGTH];
    int indentLevel = 0;
    int newlineFlag = 0;

    const char *ptr = rawHTML;
    while (*ptr) {
        // Skip whitespace
        if (*ptr == ' ' || *ptr == '\t') {
            ptr++;
            continue;
        }

        // Check for tags
        if (*ptr == '<') {
            const char *endPtr = strchr(ptr, '>');
            if (endPtr) {
                size_t tagLength = endPtr - ptr + 1;
                strncpy(buffer, ptr, tagLength);
                buffer[tagLength] = '\0';

                // Process the tag
                processTag(buffer, &indentLevel, &newlineFlag);
                ptr += tagLength; // Move the pointer past the tag
            } else {
                break; // No closing '>', break out
            }
        } else {
            // Print text content
            const char *endText = strchr(ptr, '<');
            if (endText) {
                size_t textLength = endText - ptr;
                strncpy(buffer, ptr, textLength);
                buffer[textLength] = '\0';

                if (newlineFlag) {
                    printIndented("", indentLevel);
                    newlineFlag = 0;
                }
                printf("%s", buffer);
                ptr += textLength; // Move the pointer past the text
            } else {
                printf("%s", ptr);
                break; // print the rest
            }
        }
    }
}

void printIndented(const char *line, int indentLevel) {
    for (int i = 0; i < indentLevel * INDENT_SIZE; i++) {
        putchar(' ');
    }
    printf("%s", line);
}

void processTag(const char *tag, int *indentLevel, int *newlineFlag) {
    if (strstr(tag, "</") == tag) {
        // Closing tag
        (*indentLevel)--; // Decrease indent level
        printIndented(tag, *indentLevel);
        *newlineFlag = 1;
    } else {
        // Handle self-closing tags and opening tag
        printIndented(tag, *indentLevel);

        if (strstr(tag, "/>") == NULL && tag[strlen(tag) - 2] != '/') {
            (*indentLevel)++; // Increase indent level
        }
        *newlineFlag = 1;
    }
}