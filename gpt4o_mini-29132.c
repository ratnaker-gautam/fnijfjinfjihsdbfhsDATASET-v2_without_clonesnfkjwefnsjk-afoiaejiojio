//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256

// Function to sanitize input by removing unwanted characters
void sanitize_input(const char *input, char *output) {
    int j = 0; // Output index
    for (int i = 0; input[i] != '\0' && j < BUFFER_SIZE - 1; i++) {
        char ch = input[i];
        // Allow only alphanumeric characters and a few special characters
        if (isalnum(ch) || ch == '_' || ch == '-' || ch == '@' || ch == '.') {
            output[j++] = ch; // Store valid character
        }
    }
    output[j] = '\0'; // Null terminate the sanitized string
}

// Function to display an error message and exit
void error_exit(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(EXIT_FAILURE);
}

// Function to get user input safely
void get_user_input(char *buffer) {
    printf("Please enter your input (max length %d): ", BUFFER_SIZE - 1);
    if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) {
        error_exit("Failed to read input.");
    }
    // Remove newline character if present
    buffer[strcspn(buffer, "\n")] = '\0';
}

// Main function
int main() {
    char raw_input[BUFFER_SIZE];
    char sanitized_output[BUFFER_SIZE];

    // Get user input
    get_user_input(raw_input);
    
    // Sanitize the input
    sanitize_input(raw_input, sanitized_output);
    
    // Display the sanitized output
    printf("Sanitized output: %s\n", sanitized_output);

    // Challenge #1: Ask user to input a number and validate it
    char number_input[BUFFER_SIZE];
    int number;

    while (1) {
        printf("Please enter a number (0-100): ");
        get_user_input(number_input);
        
        // Check if the input is a valid number
        char *endptr;
        number = strtol(number_input, &endptr, 10);
        
        if (endptr == number_input || *endptr != '\0' || number < 0 || number > 100) {
            printf("Invalid input. Please enter a number between 0 and 100.\n");
        } else {
            break; // Break out of the loop if valid
        }
    }

    printf("You entered the valid number: %d\n", number);

    // Challenge #2: Ask the user for their email and sanitize it
    char email_input[BUFFER_SIZE];
    char sanitized_email[BUFFER_SIZE];

    get_user_input(email_input);
    sanitize_input(email_input, sanitized_email);

    // Check if it looks like a valid email
    if (strchr(sanitized_email, '@') && strchr(sanitized_email, '.')) {
        printf("Valid email input: %s\n", sanitized_email);
    } else {
        printf("Invalid email format. Please ensure it contains '@' and '.'\n");
    }

    // Challenge #3: Ask the user for their website URL and sanitize it
    char url_input[BUFFER_SIZE];
    char sanitized_url[BUFFER_SIZE];

    get_user_input(url_input);
    sanitize_input(url_input, sanitized_url);

    // Check if it looks like a valid URL with some basic checks
    if (strstr(sanitized_url, "http://") || strstr(sanitized_url, "https://")) {
        printf("Valid URL input: %s\n", sanitized_url);
    } else {
        printf("URL must start with 'http://' or 'https://'\n");
    }

    // Farewell message
    printf("Thank you for using the input sanitizer! Goodbye!\n");

    return 0;
}