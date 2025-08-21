//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Function to sanitize user input
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH + 1];
    int index = 0;

    // Iterate through each character of the input
    for(int i = 0; input[i] != '\0' && index < MAX_INPUT_LENGTH; i++) {
        // Check if the character is alphanumeric or a space
        if(isalnum(input[i]) || isspace(input[i])) {
            sanitized[index++] = input[i];
        }
    }
    sanitized[index] = '\0';  // Null-terminate the sanitized string

    // Copy sanitized input back to the original input buffer
    strcpy(input, sanitized);
}

// Function to get input from the user and sanitize it
void get_input(char *input) {
    printf("Enter a string (max %d characters): ", MAX_INPUT_LENGTH);
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Removing newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    sanitize_input(input);
}

int main(void) {
    char user_input[MAX_INPUT_LENGTH + 1];

    // Infinite loop, break on valid input
    while(1) {
        get_input(user_input);

        // Check if the sanitized output is empty
        if(strlen(user_input) == 0) {
            printf("Input is invalid. Please try again.\n");
        } else {
            printf("Sanitized input: '%s'\n", user_input);
            break;  // Valid input received; exit the loop
        }
    }

    // Further processing of the sanitized input can go here
    // For demonstration, we will just print a completion message
    printf("Input processing completed. Thank you for your input!\n");

    return 0;
}