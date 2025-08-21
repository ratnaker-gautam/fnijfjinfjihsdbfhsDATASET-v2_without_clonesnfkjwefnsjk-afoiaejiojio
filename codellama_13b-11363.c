//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: Sherlock Holmes
/*
 * Sherlock Holmes HTML Beautifier
 *
 * This program takes a string as input and returns a string with HTML tags
 * beautified.
 */

#include <stdio.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

void beautify_html(char *input, char *output) {
    int i, j, k;
    char tag[MAX_INPUT_SIZE];
    char new_tag[MAX_INPUT_SIZE];

    // Initialize variables
    i = 0;
    j = 0;
    k = 0;

    // Loop through each character in the input string
    while (input[i] != '\0') {
        // Check if we have reached the end of the tag
        if (input[i] == '>') {
            // Add a newline and indent
            output[j++] = '\n';
            output[j++] = '\t';

            // Copy the tag to a new string
            strcpy(new_tag, tag);

            // Add the new tag to the output
            strcat(output, new_tag);

            // Reset the tag
            memset(tag, 0, sizeof(tag));
            k = 0;
        } else {
            // Add the character to the tag
            tag[k++] = input[i];
        }

        // Increment the index
        i++;
    }

    // Add a newline and indent at the end of the output
    output[j++] = '\n';
    output[j++] = '\t';
    output[j++] = '\0';
}

int main() {
    // Test the beautifier
    char input[] = "<html><body><h1>Hello, world!</h1></body></html>";
    char output[MAX_INPUT_SIZE];

    // Beautify the HTML
    beautify_html(input, output);

    // Print the output
    printf("%s\n", output);

    return 0;
}