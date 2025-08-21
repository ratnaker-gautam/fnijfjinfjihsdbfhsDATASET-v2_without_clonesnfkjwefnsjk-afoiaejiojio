//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAB_SIZE 4
#define SPACE_SIZE 2

// Function to remove unnecessary whitespaces and tabs
void clean_html(char *html) {
    char *token, *new_html = NULL;

    // Tokenize the HTML into individual elements
    while ((token = strtok(html, "<")) != NULL) {
        // Remove leading and trailing whitespaces
        token = strtok(token, " \t");

        // Remove any empty elements
        if (*token == '\0') continue;

        // Concatenate the token with the new HTML
        new_html = strcat(new_html, token);
        new_html = strcat(new_html, " ");
    }

    // Remove any remaining whitespaces
    new_html = strtok(new_html, " ");

    // Set the new HTML string
    html = new_html;
}

// Function to beautify the HTML
void beautify_html(char *html) {
    char *token, *new_html = NULL;
    int line_count = 1;

    // Tokenize the HTML into individual elements
    while ((token = strtok(html, "<")) != NULL) {
        // Check if the current line exceeds the maximum line length
        if (strlen(token) > 70) {
            // Wrap the token in a new line if it exceeds the maximum length
            new_html = strcat(new_html, "\n");
            new_html = strcat(new_html, token);
            line_count++;
        } else {
            // Add a space before the token if it's not the first element
            if (strtok(NULL, "<") != NULL) {
                new_html = strcat(new_html, " ");
            }
            new_html = strcat(new_html, token);
        }
    }

    // Add a final newline if the last token is not the first element
    if (strtok(NULL, "<") != NULL) {
        new_html = strcat(new_html, "\n");
    }

    // Set the new HTML string
    html = new_html;

    // Print the beautified HTML with line counts
    printf("Beautified HTML with %d lines\n", line_count);
}

int main() {
    char html[] = "<p>This is some sample text.</p><span>This is some sample text.</span>";

    // Beautify the HTML
    beautify_html(html);

    // Clean the HTML
    clean_html(html);

    // Print the final HTML
    printf("%s\n", html);

    return 0;
}