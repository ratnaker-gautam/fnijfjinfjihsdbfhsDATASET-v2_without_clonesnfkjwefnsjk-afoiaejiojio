//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define SANITIZED_BUFFER_SIZE 256

void sanitize_input(char *input, char *output) {
    char *ptr = output;
    while (*input) {
        if (isalnum((unsigned char)*input) || ispunct((unsigned char)*input)) {
            *ptr++ = *input; // Copy valid character
        }
        input++;
    }
    *ptr = '\0'; // Null-terminate the sanitized string
}

int is_valid_choice(char choice) {
    return (choice >= '1' && choice <= '3'); // Valid choices are '1', '2', '3'
}

void display_menu() {
    printf("Welcome to the Input Sanitizer Program!\n");
    printf("Please choose an option:\n");
    printf("1. Enter your name\n");
    printf("2. Enter your email\n");
    printf("3. Exit\n");
}

void process_name() {
    char input[MAX_INPUT_LENGTH];
    char sanitized_output[SANITIZED_BUFFER_SIZE];

    printf("Please enter your name (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    sanitize_input(input, sanitized_output);
    
    printf("Sanitized Name: %s\n", sanitized_output);
}

void process_email() {
    char input[MAX_INPUT_LENGTH];
    char sanitized_output[SANITIZED_BUFFER_SIZE];

    printf("Please enter your email (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    sanitize_input(input, sanitized_output);

    printf("Sanitized Email: %s\n", sanitized_output);
}

int main() {
    char choice[3]; // Space for option and null-terminator
    char sanitized_choice[3];

    while (1) {
        display_menu();
        
        printf("Enter your choice: ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove trailing newline

        sanitize_input(choice, sanitized_choice);

        if (!is_valid_choice(sanitized_choice[0])) {
            printf("Invalid choice. Please select option 1, 2, or 3.\n");
            continue;
        }

        switch (sanitized_choice[0]) {
            case '1':
                process_name();
                break;
            case '2':
                process_email();
                break;
            case '3':
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("This should never happen, invalid branch reference.\n");
                break;
        }
    }

    return 0;
}