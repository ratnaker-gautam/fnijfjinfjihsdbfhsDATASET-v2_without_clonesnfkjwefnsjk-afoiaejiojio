//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 1024
#define INDENT_SIZE 4

void beautifyHTML(const char *html) {
    int indentLevel = 0;
    char indent[INDENT_SIZE + 1];
    memset(indent, ' ', INDENT_SIZE);
    indent[INDENT_SIZE] = '\0';
    
    bool insideTag = false;
    bool closingTag = false;

    for (int i = 0; html[i] != '\0'; i++) {
        if (html[i] == '<') {
            // Check if it’s a closing tag
            if (html[i + 1] == '/') {
                closingTag = true;
            } else {
                closingTag = false;
            }

            if (!insideTag && i > 0) {
                // Print newline before opening a new tag
                printf("\n");
            }
            
            // Print indent based on the current level
            if (!closingTag) {
                for (int j = 0; j < indentLevel; j++) {
                    printf("%s", indent);
                }
            }
            
            // Print the current tag
            insideTag = true;
            while (html[i] != '>' && html[i] != '\0') {
                putchar(html[i]);
                i++;
            }
            putchar(html[i]); // print '>'
            
            // Increase or decrease the indent level
            if (!closingTag) {
                indentLevel++;
            } else {
                indentLevel--;
            }
        } else {
            if (insideTag && html[i] == '>') {
                insideTag = false;
            }
            // Print content outside of tags normally
            if (!insideTag) {
                putchar(html[i]);
            }
        }
    }
}

int main() {
    char *htmlInput = (char *)malloc(MAX_LENGTH);
    if (htmlInput == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }
    
    printf("Enter your HTML code (terminate with EOF (Ctrl+D)):\n");
    
    // Read multiple lines of input until EOF
    size_t totalLength = 0;
    while (fgets(htmlInput + totalLength, MAX_LENGTH - totalLength, stdin) != NULL) {
        totalLength += strlen(htmlInput + totalLength);
        if (totalLength >= MAX_LENGTH - 1) {
            break; // Prevent overflow
        }
    }
    
    printf("\nBeautified HTML:\n");
    beautifyHTML(htmlInput);
    
    free(htmlInput);
    return 0;
}