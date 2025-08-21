//Falcon-180B DATASET v1.0 Category: Error handling ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
int is_valid_input(char *input);
void handle_error(char *error_message);

// Main function
int main() {
    char input[100];

    // Get user input
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Check if input is valid
    if (!is_valid_input(input)) {
        handle_error("Invalid input. Please enter a string with at least 3 characters. ");
        return 1;
    }

    // Convert input to uppercase
    for (int i = 0; i < strlen(input); i++) {
        input[i] = toupper(input[i]);
    }

    // Print input in reverse order
    printf("Input in reverse order: ");
    for (int i = strlen(input) - 1; i >= 0; i--) {
        printf("%c", input[i]);
    }

    return 0;
}

// Function to check if input is valid
int is_valid_input(char *input) {
    if (strlen(input) < 3) {
        return 0;
    }

    return 1;
}

// Function to handle errors
void handle_error(char *error_message) {
    printf("%s\n", error_message);
    exit(1);
}