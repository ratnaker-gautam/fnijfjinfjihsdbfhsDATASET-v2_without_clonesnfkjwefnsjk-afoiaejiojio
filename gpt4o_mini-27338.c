//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Sanitization function to check for malicious input
int is_valid_input(const char *input) {
    // Check for empty input
    if (input == NULL || strlen(input) == 0) {
        return 0;
    }

    // Allow only alphanumeric characters and spaces
    for (int i = 0; i < strlen(input); i++) {
        if (!isalnum(input[i]) && input[i] != ' ') {
            return 0; // Invalid character found
        }
    }
    
    return 1; // Input is valid
}

// Function to sanitize the input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;

    for (int i = 0; i < strlen(input); i++) {
        if (isalnum(input[i]) || input[i] == ' ') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';
    strcpy(input, sanitized); // Copy sanitized output back to input
}

// Function to gather statistical data from user inputs
void get_user_statistics() {
    char input[MAX_INPUT_LENGTH];
    int valid_inputs_count = 0;
    int total_length = 0;

    printf("Welcome to the User Input Statistics Program!\n");
    printf("Enter inputs one at a time (Type 'exit' to finish):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove the newline character from input
        input[strcspn(input, "\n")] = 0;

        // Break the loop when 'exit' is typed
        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Sanitize the input
        if (is_valid_input(input)) {
            printf("Valid input received: \"%s\"\n", input);
            sanitize_input(input);
            valid_inputs_count++;
            total_length += strlen(input);
        } else {
            printf("Invalid input! Only alphanumeric characters and spaces are allowed.\n");
        }
    }

    // Displaying statistics
    if (valid_inputs_count > 0) {
        printf("\nStatistics:\n");
        printf("Total valid inputs: %d\n", valid_inputs_count);
        printf("Total length of valid inputs: %d characters\n", total_length);
        printf("Average length of valid inputs: %.2f characters\n", (float)total_length/valid_inputs_count);
    } else {
        printf("No valid inputs received.\n");
    }
}

int main() {
    get_user_statistics();
    return 0;
}