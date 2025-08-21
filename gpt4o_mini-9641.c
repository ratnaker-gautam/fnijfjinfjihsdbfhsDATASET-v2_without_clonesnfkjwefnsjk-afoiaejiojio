//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INDENT_SIZE 2

void beautify_html(const char *html) {
    int indent_level = 0;
    char current_line[MAX_LINE_LENGTH];
    int i = 0, j = 0;
    
    while (html[i] != '\0') {
        // Start of a new line
        if (html[i] == '<') {
            // Print the indentation
            for (int k = 0; k < indent_level; k++) {
                printf(" ");
            }
            // Check if there's a closing tag
            if (html[i + 1] == '/') {
                indent_level -= INDENT_SIZE;
            }
            // Copy the tag to the current line
            while (html[i] != '>' && html[i] != '\0') {
                current_line[j++] = html[i++];
            }
            // Include the closing '>'
            if (html[i] == '>') {
                current_line[j++] = html[i];
            }
            current_line[j] = '\0';
            printf("%s\n", current_line);
            j = 0; // Reset for the next line
            
            if (html[i + 1] != '/') {
                indent_level += INDENT_SIZE; // Increase on opening tags
            }
        }
        i++;
    }
}

int main() {
    const char *html_input = 
    "<html><head><title>Test</title></head><body>"
    "<h1>Hello, World!</h1><p>This is a <b>test</b> paragraph.</p>"
    "<div><span>Nested elements</span></div>"
    "</body></html>";

    printf("Original HTML:\n%s\n\n", html_input);
    printf("Beautified HTML:\n");
    beautify_html(html_input);

    return 0;
}