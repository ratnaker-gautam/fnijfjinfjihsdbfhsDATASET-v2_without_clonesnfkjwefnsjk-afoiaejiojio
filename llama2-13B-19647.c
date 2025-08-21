//LLAMA2-13B DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 80
#define MAX_INDENT 4

// Retro-style function to print a string with a trailing newline
void printh(const char* str) {
    printf("%s\n", str);
}

// Retro-style function to print an integer with a leading zero
void printi(int num) {
    printf("%04d", num);
}

// Function to beautify HTML code
void html_beautify(char* input) {
    // Retrieve the number of lines in the input string
    int num_lines = strcspn(input, "\n");

    // Create a new buffer to hold the beautified HTML
    char* output = malloc(num_lines * MAX_LINE_LENGTH + 1);

    // Iterate over each line of the input string
    for (int i = 0; i < num_lines; i++) {
        // Retrieve the current line from the input string
        char* line = strsep(&input, "\n");

        // Trim any leading or trailing whitespace from the line
        trim(line);

        // If the line is empty, skip it
        if (!line[0]) continue;

        // Determine the indent level for this line
        int indent = 0;
        for (int j = 0; j < MAX_INDENT; j++) {
            if (line[j] == ' ') {
                indent++;
            } else {
                break;
            }
        }

        // Print the line with the appropriate indent
        printh(output);
        for (int j = 0; j < indent; j++) {
            printh("    ");
        }
        printh(line);
        printh("\n");
    }

    // Print the final line of the output string
    printh(output);

    // Free the output buffer
    free(output);
}

// Helper function to trim whitespace from a string
void trim(char* str) {
    char* start = str;
    char* end = strchr(start, '\0');
    while (isspace(end[-1])) end--;
    strcpy(str, start);
}

int main() {
    // Example input string
    char input[] = "Hello world!<br>\nThis is a<br>\nmultiline\nstring.";

    // Beautify the HTML code
    html_beautify(input);

    return 0;
}