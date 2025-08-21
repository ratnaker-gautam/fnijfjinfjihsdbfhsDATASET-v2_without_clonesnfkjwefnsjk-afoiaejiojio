//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];
    int i, j;
    int is_sanitized = 0;
    int is_valid_input = 0;

    printf("Enter a string to sanitize: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove leading/trailing whitespace
    input[strcspn(input, "\n")] = '\0';
    input[strspn(input, " \t\r\n")] = '\0';

    // Check if input is empty
    if (strlen(input) == 0) {
        printf("Error: Input cannot be empty.\n");
        exit(EXIT_FAILURE);
    }

    is_valid_input = 1;

    // Sanitize input
    for (i = 0, j = 0; i < strlen(input); i++) {
        if (input[i] >= 'a' && input[i] <= 'z') {
            sanitized_input[j++] = input[i];
        } else if (input[i] >= 'A' && input[i] <= 'Z') {
            sanitized_input[j++] = input[i] + 32;
        } else if (input[i] >= '0' && input[i] <= '9') {
            sanitized_input[j++] = input[i];
        } else if (input[i] == '.' || input[i] == '-' || input[i] == '_') {
            sanitized_input[j++] = input[i];
        } else {
            is_valid_input = 0;
        }
    }

    sanitized_input[j] = '\0';

    // Check if input is valid
    if (!is_valid_input) {
        printf("Error: Invalid input.\n");
        exit(EXIT_FAILURE);
    }

    // Output sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    return 0;
}