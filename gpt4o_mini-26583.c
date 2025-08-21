//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Function to sanitize user input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH] = {0};
    int j = 0;

    for (int i = 0; i < strlen(input); i++) {
        // Allow only alphanumeric characters and spaces
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        } else {
            printf("Oop! Found an unwanted character: '%c' - It has been removed.\n", input[i]);
        }
    }

    sanitized[j] = '\0'; // Null terminate the sanitized string
    strcpy(input, sanitized); // Copy the sanitized string back to input
}

// Function to get user input, sanitize it and display it
void get_user_input() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character from fgets input
        input[strcspn(input, "\n")] = '\0';

        // Display the original input
        printf("Original Input: '%s'\n", input);

        // Sanitize the input
        sanitize_input(input);
        
        // Display the sanitized input
        printf("Sanitized Input: '%s'\n", input);
    } else {
        fprintf(stderr, "Error reading input!\n");
    }
}

int main() {
    char choice;
    do {
        get_user_input();
        printf("Do you want to enter another string? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // Clear the buffer
        
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the User Input Sanitizer! Have a great day!\n");
    return 0;
}