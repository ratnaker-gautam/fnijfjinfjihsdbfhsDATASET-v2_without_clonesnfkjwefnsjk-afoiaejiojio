//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

// Function to sanitize user input
void sanitizeInput(char *input) {
    char sanitizedInput[MAX_INPUT_SIZE] = {0}; // Initialize an empty sanitized input array
    int j = 0; // Counter for sanitized input

    // Loop through each character in the original input
    for (int i = 0; i < strlen(input); i++) {
        // Check for alphabetic characters and numbers
        if (isalnum((unsigned char)input[i])) {
            sanitizedInput[j++] = input[i]; // Add valid characters to the sanitized array
        } else {
            printf("Oops! Invalid character '%c' removed from input.\n", input[i]);
        }
    }

    sanitizedInput[j] = '\0'; // Null-terminate the sanitized string
    strcpy(input, sanitizedInput); // Copy sanitized input back to the original input
}

// Function to display a cheerful message
void displayMessage(const char *input) {
    printf("🎉 Hooray! You've entered a sanitized input: %s 🎉\n", input);
}

int main() {
    char userInput[MAX_INPUT_SIZE];

    printf("🌟 Welcome to the Cheerful Input Sanitizer! 🌟\n");
    printf("Please enter a string (max %d characters): ", MAX_INPUT_SIZE - 1);
    
    // Get user input
    if (fgets(userInput, sizeof(userInput), stdin) != NULL) {
        userInput[strcspn(userInput, "\n")] = 0; // Remove the trailing newline character
    } else {
        fprintf(stderr, "Oops! Couldn't read your input. Please try again. 🙁 \n");
        return 1; // Exit with an error
    }

    printf("😄 You entered: %s\n", userInput);

    // Sanitizing the input
    sanitizeInput(userInput);
    
    // Displaying the sanitized input
    displayMessage(userInput);

    printf("🌈 Thank you for using our sanitizer! Have a wonderful day! 🌈\n");
    return 0; // Successful completion
}