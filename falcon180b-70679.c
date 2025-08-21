//Falcon-180B DATASET v1.0 Category: Error handling ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ERROR_LENGTH 2048

// Function prototypes
void handle_error(char* error_message);
int is_valid_input(char* input);

int main() {
    char input_buffer[MAX_LINE_LENGTH];
    char error_buffer[MAX_ERROR_LENGTH];

    printf("Welcome to the Visionary Error Handling Example Program!\n");
    printf("Please enter your name:\n");

    // Read user input
    fgets(input_buffer, MAX_LINE_LENGTH, stdin);

    // Remove newline character from input
    input_buffer[strcspn(input_buffer, "\n")] = '\0';

    // Check if input is valid
    if (!is_valid_input(input_buffer)) {
        sprintf(error_buffer, "Invalid input: %s", input_buffer);
        handle_error(error_buffer);
        exit(1);
    }

    printf("Hello, %s!\n", input_buffer);

    return 0;
}

void handle_error(char* error_message) {
    printf("Error: %s\n", error_message);
}

int is_valid_input(char* input) {
    // Check if input is within valid length range
    if (strlen(input) < 3 || strlen(input) > 20) {
        return 0;
    }

    // Check if input contains only alphabetic characters
    for (int i = 0; i < strlen(input); i++) {
        if (!isalpha(input[i])) {
            return 0;
        }
    }

    return 1;
}