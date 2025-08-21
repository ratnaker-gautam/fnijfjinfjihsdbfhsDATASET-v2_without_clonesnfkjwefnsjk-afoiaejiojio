//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024

int main() {
    char input[MAX_INPUT_LENGTH];
    int i, valid;

    printf("Enter your input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove leading and trailing whitespace
    for (i = 0; i < strlen(input); i++) {
        if (!isspace(input[i])) {
            break;
        }
    }
    for (i = strlen(input) - 1; i >= 0; i--) {
        if (!isspace(input[i])) {
            break;
        }
    }

    // Check if the input is empty
    if (i < 0) {
        printf("Error: Input is empty.\n");
        return EXIT_FAILURE;
    }

    // Check if the input contains any invalid characters
    valid = 1;
    for (i = 0; i <= i; i++) {
        if (!isalnum(input[i]) && input[i] != '.' && input[i] != '_') {
            valid = 0;
            break;
        }
    }

    if (!valid) {
        printf("Error: Input contains invalid characters.\n");
        return EXIT_FAILURE;
    }

    // Check if the input is too long
    if (strlen(input) > MAX_INPUT_LENGTH) {
        printf("Error: Input is too long.\n");
        return EXIT_FAILURE;
    }

    // The input is valid
    printf("Input is valid.\n");
    return EXIT_SUCCESS;
}