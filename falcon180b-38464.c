//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_INPUT_LENGTH 100

// Function to check if a given character is a letter or a number
int is_valid_char(char c) {
    if (isalpha(c) || isdigit(c)) {
        return 1;
    }
    return 0;
}

// Recursive function to sanitize user input
void sanitize_input(char *input) {
    int i, j;
    char valid_input[MAX_INPUT_LENGTH];
    valid_input[0] = '\0';

    // Check if input is empty or contains only whitespace characters
    if (strlen(input) == 0 || strspn(input, " \t\n") == strlen(input)) {
        printf("Invalid input. Please enter a valid string.\n");
        exit(1);
    }

    // Remove leading and trailing whitespace characters
    for (i = 0; i < strlen(input); i++) {
        if (!isspace(input[i])) {
            break;
        }
    }
    for (j = strlen(input) - 1; j >= 0; j--) {
        if (!isspace(input[j])) {
            break;
        }
    }
    strncpy(valid_input, &input[i], j - i + 1);
    valid_input[j - i + 1] = '\0';

    // Check if input contains only valid characters
    for (i = 0; i < strlen(valid_input); i++) {
        if (!is_valid_char(valid_input[i])) {
            printf("Invalid character found in input.\n");
            exit(1);
        }
    }

    // If input is valid, copy it to the original input buffer
    strcpy(input, valid_input);
}

int main() {
    char input[MAX_INPUT_LENGTH];

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Sanitize user input
    sanitize_input(input);

    // Print sanitized input
    printf("Sanitized input: %s\n", input);

    return 0;
}