//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to beautify HTML code
void beautify_html(char* html) {
    // Initialize variables
    int i, j;
    char* line = html;
    char* line_end = html + strlen(html);
    char* line_start = html;
    char* line_end_new = html;
    char* line_start_new = html;
    char* buf = (char*)malloc(strlen(html) + 1);
    int indent_level = 0;
    int line_length = 0;

    // Loop through each line of the HTML code
    while (line < line_end) {
        // Check if the line is empty
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\t') {
            // If the line is empty, skip it
            line++;
            continue;
        }

        // Check if the line is a closing tag
        if (line[0] == '/') {
            // If the line is a closing tag, decrement the indent level
            indent_level--;
        }

        // Add a newline and the appropriate amount of indentation to the line
        line_length = line - line_start;
        memcpy(buf, line_start, line_length);
        for (i = 0; i < indent_level; i++) {
            buf[line_length + i] = ' ';
        }
        buf[line_length + indent_level] = '\n';
        buf[line_length + indent_level + 1] = '\0';

        // Copy the beautified line to the new buffer
        memcpy(line_start_new, buf, line_length + indent_level + 1);
        line_start_new += line_length + indent_level + 1;

        // Check if the line is an opening tag
        if (line[0] != '/') {
            // If the line is an opening tag, increment the indent level
            indent_level++;
        }

        // Find the end of the line
        while (line < line_end && line[0] != '\n' && line[0] != '\r' && line[0] != '\t') {
            line++;
        }
        line_start = line;
    }

    // Copy the remaining characters to the new buffer
    memcpy(line_start_new, line_end, line_end - line_start);

    // Print the beautified HTML code
    printf("%s", buf);

    // Free the buffer
    free(buf);
}

int main() {
    char* html = "<html><head><title>Test</title></head><body><h1>Hello World!</h1></body></html>";
    beautify_html(html);
    return 0;
}