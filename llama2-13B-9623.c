//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENT 4

// Function to calculate the number of spaces needed for indentation
int calculate_indentation(int level) {
    return level * MAX_INDENT;
}

// Function to pretty print a line of HTML
void pretty_print_line(char *line) {
    int level = 0;
    int i;
    char *spaces = "";

    // Calculate the number of spaces needed for indentation
    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == '<') {
            level++;
        } else if (line[i] == '>') {
            level--;
        }

        // Add spaces for indentation
        spaces = spaces + calculate_indentation(level);
    }

    // Print the line with spaces
    printf("%s%s\n", spaces, line);
}

// Function to pretty print an HTML document
void pretty_print_document(char *document) {
    char *line = document;

    // Loop through each line of the document
    while (*line != '\0') {
        // Pretty print the current line
        pretty_print_line(line);

        // Advance to the next line
        line++;
    }
}

int main() {
    char document[] = "<html><body><p>This is a paragraph of text.</p><ul><li>This is a list item.</li></ul></body></html>";

    // Pretty print the document
    pretty_print_document(document);

    return 0;
}