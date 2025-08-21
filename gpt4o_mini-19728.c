//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

void beautify_html(const char* html) {
    int indent_level = 0;
    bool inside_tag = false;
    bool closing_tag = false;
    bool self_closing_tag = false;

    char buffer[BUFFER_SIZE];
    char current_char;
    int i = 0, j = 0;

    while (html[i] != '\0') {
        current_char = html[i];

        if (current_char == '<') {
            if (html[i + 1] == '/') {
                // Closing tag
                closing_tag = true;
            } else if (html[i + 1] == '!' || html[i + 1] == '?') {
                // Comment or declaration tag
                while (html[i] != '>' && html[i] != '\0') {
                    buffer[j++] = html[i++];
                }
                buffer[j++] = html[i++];
                continue;
            } else {
                // Opening tag
                indent_level++;
            }
            inside_tag = true;

            // Print newline and indentation before tag
            buffer[j++] = '\n';
            for (int k = 0; k < (indent_level - (closing_tag ? 1 : 0)) * INDENT_SIZE; k++) {
                buffer[j++] = ' ';
            }
        } 
        else if (current_char == '>') {
            inside_tag = false;
            // Print closing tag
            if (closing_tag) {
                closing_tag = false;
                indent_level--;
            }

            buffer[j++] = current_char; // Add the '>'
            buffer[j] = '\0';
            printf("%s", buffer);
            j = 0; // Reset buffer index
            continue;
        } 
        else if (inside_tag && (current_char == '/' && html[i + 1] == '>')) {
            // Self-closing tag
            self_closing_tag = true;
            buffer[j++] = current_char;
            i++;
        }

        // Add current character to buffer
        buffer[j++] = current_char;
        i++;
    }

    // End of Input, output what is left in buffer
    buffer[j] = '\0';
    if (j > 0) {
        printf("%s", buffer);
    }
}

int main() {
    char buffer[BUFFER_SIZE];
    printf("Enter HTML code (CTRL+D to end input):\n");

    // Read HTML input
    int read_chars;
    while ((read_chars = fread(buffer, sizeof(char), BUFFER_SIZE, stdin)) > 0) {
        buffer[read_chars] = '\0'; // Null-terminate
        beautify_html(buffer);
    }

    return 0;
}