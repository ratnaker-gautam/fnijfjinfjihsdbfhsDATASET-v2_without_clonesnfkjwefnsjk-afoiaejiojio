//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT_LEVEL 10

void beautify_html(const char *input, char *output) {
    int indent_level = 0;
    int j = 0; // Output index
    int in_tag = 0; // Flag to check if we are in a tag

    // Iterate over each character in the input HTML
    for (int i = 0; input[i] != '\0'; i++) {
        // Check for opening tag
        if (input[i] == '<' && input[i + 1] != '/') {
            // Add an indent before opening tag, if required
            if (in_tag) {
                output[j++] = '\n';
                for (int k = 0; k < indent_level; k++) {
                    output[j++] = ' ';
                    output[j++] = ' '; // Two spaces for indent
                }
            }
            in_tag = 1; // We are in a tag
            // Add the opening tag
            output[j++] = input[i];
            // Check if it is a closing tag
            while (input[i + 1] != '>' && input[i + 1] != '\0') {
                if (input[i + 1] == '<' && input[i + 2] == '/') {
                    indent_level--; // Decrease indent level for closing tags
                }
                i++;
                output[j++] = input[i];
            }
            output[j++] = input[i]; // Add closing '>'
            indent_level++; // Increase indent level
        } 
        // Check for closing tag
        else if (input[i] == '<' && input[i + 1] == '/') {
            // Don't add a newline before the closing tag
            output[j++] = input[i];
            while (input[i + 1] != '>' && input[i + 1] != '\0') {
                i++;
                output[j++] = input[i];
            }
            output[j++] = input[i]; // Add closing '>'
            indent_level--; // Decrease indent level
        } 
        // White space handling
        else if (input[i] == '\n' || input[i] == '\r') {
            // Skip new lines
            if (in_tag) {
                continue;
            }
            output[j++] = '\n'; // Preserve the new line in output
            for (int k = 0; k < indent_level; k++) {
                output[j++] = ' ';
                output[j++] = ' '; // Two spaces for indent
            }
        } 
        else {
            // Regular characters
            output[j++] = input[i];
            in_tag = 0; // We are not in a tag anymore
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char html_input[MAX_LINE_LENGTH];
    char html_output[MAX_LINE_LENGTH * 2]; // Allow more space for formatted output

    printf("Enter raw HTML code (end with a blank line):\n");
    
    // Read multi-line input
    while (fgets(html_input, sizeof(html_input), stdin) && strcmp(html_input, "\n") != 0) {
        strcat(html_output, html_input);
    }

    // Beautify the HTML input
    beautify_html(html_output, html_output);

    printf("\nBeautified HTML code:\n%s\n", html_output);
    
    return 0;
}