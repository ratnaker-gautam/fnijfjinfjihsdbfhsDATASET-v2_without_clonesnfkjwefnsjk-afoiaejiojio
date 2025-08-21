//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1024

int main() {
    char input[MAX_INPUT_LENGTH];
    int input_length;
    int i;

    printf("Enter your input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    input_length = strlen(input);

    // Remove any newline characters from the end of the input
    while (input_length > 0 && (input[input_length - 1] == '\n' || input[input_length - 1] == '\r')) {
        input_length--;
    }

    // Check for any invalid characters in the input
    for (i = 0; i < input_length; i++) {
        if (!isalnum(input[i]) && input[i] != ' ' && input[i] != '_') {
            printf("Invalid character '%c' found in input\n", input[i]);
            return 1;
        }
    }

    // Sanitize the input by converting any HTML special characters to their corresponding entities
    for (i = 0; i < input_length; i++) {
        switch (input[i]) {
            case '<':
                input[i] = '&lt;';
                break;
            case '>':
                input[i] = '&gt;';
                break;
            case '&':
                input[i] = '&amp;';
                break;
            case '"':
                input[i] = '&quot;';
                break;
            case '\'':
                input[i] = '&#39;';
                break;
        }
    }

    // Print the sanitized input
    printf("Sanitized input: %s\n", input);

    return 0;
}