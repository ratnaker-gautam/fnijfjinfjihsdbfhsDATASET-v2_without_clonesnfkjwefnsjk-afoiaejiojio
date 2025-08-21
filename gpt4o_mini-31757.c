//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function declarations
void sanitize_input(char *input, char *sanitized);
int is_valid_character(char c);

int main() {
    char input[MAX_INPUT_LENGTH];
    char sanitized[MAX_INPUT_LENGTH];
    
    printf("Welcome to the Input Sanitizer Program!\n");
    printf("Please enter a string (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character at the end if it exists
        input[strcspn(input, "\n")] = 0;  
        
        // Sanitize the input
        sanitize_input(input, sanitized);
        
        // Output the sanitized string
        printf("Sanitized input: \"%s\"\n", sanitized);
    } else {
        fprintf(stderr, "Error reading input.\n");
    }
    
    return 0;
}

// Function to sanitize the user input
void sanitize_input(char *input, char *sanitized) {
    int j = 0;
    
    // Iterate through each character in the input
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        // Check if the character is valid
        if (is_valid_character(input[i])) {
            sanitized[j++] = input[i];
        } else {
            // Replace invalid characters with '_'
            sanitized[j++] = '_';
        }
    }
    // Null-terminate the sanitized string
    sanitized[j] = '\0';
}

// Function to check if a character is valid
int is_valid_character(char c) {
    return (isalpha(c) || isdigit(c) || c == ' ' || c == '-' || c == '_');
}

// Function to print the help message
void print_help() {
    printf("Input Sanitizer Help:\n");
    printf("This program sanitizes your input by removing unwanted characters.\n");
    printf("Valid characters are: alphabets (A-Z, a-z), digits (0-9), spaces, hyphens (-), and underscores (_).\n");
    printf("Any other character will be replaced with an underscore (_).\n");
}

// Function to read the user's choice
char read_user_choice() {
    char choice;
    printf("Do you want to see the help message? (y/n): ");
    choice = getchar();
    // Clear the input buffer
    while (getchar() != '\n');
    return choice;
}

// Function to handle the user's choice
void handle_user_choice() {
    char choice = read_user_choice();
    if (choice == 'y' || choice == 'Y') {
        print_help();
    } else if (choice == 'n' || choice == 'N') {
        printf("Continuing without help...\n");
    } else {
        printf("Invalid choice. Proceeding without help.\n");
    }
}