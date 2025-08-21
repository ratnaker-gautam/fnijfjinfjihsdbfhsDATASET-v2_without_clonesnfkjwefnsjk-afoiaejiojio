//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: future-proof
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;

    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        // Check if the character is alphanumeric or a space
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    
    sanitized[j] = '\0'; // Null-terminate the sanitized string
    strncpy(input, sanitized, MAX_INPUT_LENGTH); // Copy back the sanitized string
}

// Function to get user input in a safe manner
void get_user_input(char *input) {
    printf("Enter your input: ");
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove the newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
    } else {
        perror("Error reading input");
        exit(EXIT_FAILURE);
    }
}

// Function to display the sanitized user input
void display_sanitized_input(const char *input) {
    printf("Sanitized Input: %s\n", input);
}

int main() {
    char user_input[MAX_INPUT_LENGTH];

    // Get user input
    get_user_input(user_input);
    
    // Sanitize the user input
    sanitize_input(user_input);
    
    // Display the sanitized input
    display_sanitized_input(user_input);

    // Future-proofing: Ensure this program can handle more functionalities
    int choice;
    do {
        printf("Choose an option:\n");
        printf("1. Re-enter input\n");
        printf("2. Exit\n");
        printf("Your choice: ");
        
        // Get user choice
        char choice_input[10];
        get_user_input(choice_input);
        sanitize_input(choice_input);

        // Convert choice input to an integer
        if (sscanf(choice_input, "%d", &choice) != 1) {
            printf("Invalid choice! Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                get_user_input(user_input);
                sanitize_input(user_input);
                display_sanitized_input(user_input);
                break;
            case 2:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select either 1 or 2.\n");
                break;
        }
    } while (choice != 2);

    return 0;
}