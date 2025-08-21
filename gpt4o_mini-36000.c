//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

void sanitizeInput(char *input) {
    int i, j = 0;
    char temp[MAX_INPUT_LENGTH];

    // Remove any unwanted characters
    for (i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            temp[j++] = input[i];
        }
    }
    temp[j] = '\0'; // Null terminate the sanitized string

    // Copy sanitized string back to input
    strncpy(input, temp, MAX_INPUT_LENGTH);
}

void greetUser() {
    printf("\n🎉 Hello there! Welcome to the Cheery Input Sanitizer! 🎉\n");
    printf("Let's make sure your input is nice and clean! 😊\n");
}

void getUserInput(char *input) {
    printf("\nPlease enter a message (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(input, MAX_INPUT_LENGTH, stdin);
    
    // Remove trailing newline character
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

void displaySanitizedInput(const char *input) {
    printf("\n✨ Your sanitized input is: \"%s\" ✨\n", input);
}

int main() {
    // Buffer to hold user input
    char input[MAX_INPUT_LENGTH];

    // Greet the user
    greetUser();
    
    // Get user input
    getUserInput(input);
    
    // Sanitizing the input
    sanitizeInput(input);
    
    // Display the sanitized input
    displaySanitizedInput(input);

    // Cheerful parting message
    printf("\n🌈 Thank you for using the Cheery Input Sanitizer! 🌈\n");
    printf("Keep spreading joy and positivity! Bye! 👋✨\n");
    
    return 0;
}