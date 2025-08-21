//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define MAX_TOKEN_SIZE 20

// Function to check if a character is alphanumeric or not
int is_alnum(char c) {
    return (isalnum(c) || isspace(c));
}

// Function to check if a string is valid or not
int is_valid_input(char *str) {
    int i;
    int valid = 1;

    for (i = 0; str[i] != '\0'; i++) {
        if (!is_alnum(str[i])) {
            valid = 0;
            break;
        }
    }

    return valid;
}

// Function to sanitize user input
void sanitize_input(char *input) {
    int i, j;
    int len = strlen(input);

    for (i = 0; i < len; i++) {
        if (!isalnum(input[i])) {
            for (j = i; j < len; j++) {
                input[j] = input[j + 1];
            }
            len--;
            i--;
        }
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char token[MAX_TOKEN_SIZE];
    int i = 0;

    printf("Enter a string: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    if (is_valid_input(input)) {
        printf("Valid input received.\n");
        strcpy(token, input);

        // Sanitize user input
        sanitize_input(token);

        printf("Sanitized input: %s\n", token);

        // Process sanitized input here
        // ...
    } else {
        printf("Invalid input received.\n");
    }

    return 0;
}