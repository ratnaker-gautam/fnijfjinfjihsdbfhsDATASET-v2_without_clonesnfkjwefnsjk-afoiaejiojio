//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE 4096

void beautify_html(const char *input, char *output) {
    int indent_level = 0;
    int output_index = 0;
    char ch;

    for (int i = 0; input[i] != '\0'; i++) {
        ch = input[i];

        // Check for opening tag
        if (ch == '<' && input[i + 1] != '/') {
            // Add indent
            for (int j = 0; j < indent_level; j++) {
                output[output_index++] = ' ';
                output[output_index++] = ' ';
            }
            output[output_index++] = '<';

            // Increase indentation for the next level
            indent_level++;
        }
        // Check for closing tag
        else if (ch == '<' && input[i + 1] == '/') {
            indent_level--;
            // Add indent before closing tag
            for (int j = 0; j < indent_level; j++) {
                output[output_index++] = ' ';
                output[output_index++] = ' ';
            }
            output[output_index++] = '<';
        }
        else if (ch == '>') {
            output[output_index++] = ch;
            output[output_index++] = '\n';  // Add new line after tag
            continue;  // Skip to the next character
        }
        else {
            output[output_index++] = ch;
        }
    }
    output[output_index] = '\0';  // Null-terminate the output string
}

int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];

    printf("🎉 Welcome to the Cheerful HTML Beautifier! 🎉\n");
    printf("Please enter your HTML code (end with 'END'):\n");

    // Collect HTML input
    int total_chars = 0;
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "END", 3) == 0) {
            break;  // Exit loop if user enters "END"
        }
        // Store input, avoid buffer overflow
        if (total_chars + strlen(input) < MAX_INPUT_SIZE) {
            strcat(output, input);
            total_chars += strlen(input);
        } else {
            printf("🙈 Warning: Input too long! Please limit your HTML input.\n");
        }
    }

    output[0] = '\0';  // Initialize output string

    // Beautify the collected HTML
    beautify_html(output, output);

    // Display the beautified HTML
    printf("\n✨ Here is your beautifully formatted HTML:\n");
    printf("%s\n", output);

    return 0;
}