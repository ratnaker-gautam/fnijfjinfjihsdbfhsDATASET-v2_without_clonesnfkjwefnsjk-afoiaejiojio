//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 100

int main() {
    char input[MAX_INPUT_LENGTH];
    int input_length = 0;

    printf("Welcome to the C User Input Sanitizer!\n");
    printf("Enter your input (maximum %d characters):\n", MAX_INPUT_LENGTH - 1);

    while (1) {
        fgets(input, MAX_INPUT_LENGTH, stdin);
        input_length = strlen(input);

        // Check for null byte
        if (input_length == 0) {
            printf("Error: empty input.\n");
            continue;
        }

        // Check for maximum input length
        if (input_length >= MAX_INPUT_LENGTH) {
            printf("Error: input too long.\n");
            continue;
        }

        // Check for whitespace characters
        if (strspn(input, " \t\n\r") == input_length) {
            printf("Error: input contains only whitespace characters.\n");
            continue;
        }

        // Check for non-printable characters
        if (!isprint(input[0])) {
            printf("Error: input contains non-printable characters.\n");
            continue;
        }

        // Check for special characters
        if (strchr(input, '!') || strchr(input, '@') || strchr(input, '#') || strchr(input, '$') || strchr(input, '%') || strchr(input, '^') || strchr(input, '&') || strchr(input, '*') || strchr(input, '(') || strchr(input, ')') || strchr(input, '-') || strchr(input, '+') || strchr(input, '=')) {
            printf("Error: input contains special characters.\n");
            continue;
        }

        printf("Input sanitized: %s\n", input);
        break;
    }

    return 0;
}