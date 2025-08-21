//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: multivariable
/*
 * HTML Beautifier Example Program
 *
 * This program takes a string of HTML code as input and outputs
 * a beautified version of the code with indentation and spacing.
 */

#include <stdio.h>
#include <string.h>

#define INDENT_SIZE 2
#define MAX_LINE_LEN 80

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a character is a valid HTML tag
int is_html_tag(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Function to beautify a line of HTML code
void beautify_line(char *line) {
    int indent = 0;
    char *ptr = line;

    // Skip leading whitespace
    while (*ptr == ' ' || *ptr == '\t') {
        ptr++;
    }

    // Skip HTML tags
    while (*ptr != '\0' && is_html_tag(*ptr)) {
        ptr++;
    }

    // Skip attributes
    while (*ptr != '\0' && *ptr != '>') {
        ptr++;
    }

    // Skip trailing whitespace
    while (*ptr == ' ' || *ptr == '\t') {
        ptr++;
    }

    // Print indentation
    for (int i = 0; i < indent; i++) {
        printf(" ");
    }

    // Print line
    printf("%s\n", line);
}

// Main function
int main() {
    char line[MAX_LINE_LEN];

    // Read input from standard input
    while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
        // Convert line to lowercase
        to_lowercase(line);

        // Beautify line
        beautify_line(line);
    }

    return 0;
}