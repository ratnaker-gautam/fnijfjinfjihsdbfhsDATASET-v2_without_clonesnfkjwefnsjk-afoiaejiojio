//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function Prototypes
void whimsicalSanitize(char *input, char *output);
void chuckleAtInput(const char *input);
void handleExcessCharacters(char *input);
void printCheerfulMessage(char *output);

int main() {
    char whimsicalInput[MAX_LENGTH];
    char sanitizedOutput[MAX_LENGTH];

    printf("🌈 Welcome to the Curious User Input Sanitizer! 🌈\n");
    printf("Enter a string (max %d characters): ", MAX_LENGTH - 1);
    
    // Getting input from the user
    fgets(whimsicalInput, sizeof(whimsicalInput), stdin);
    
    // Handle excess characters by removing newline
    handleExcessCharacters(whimsicalInput);
    
    // Let's chuckle a moment at the input!
    chuckleAtInput(whimsicalInput);

    // Sanitize the user input
    whimsicalSanitize(whimsicalInput, sanitizedOutput);

    // Print a cheerful message with the sanitized input
    printCheerfulMessage(sanitizedOutput);
    
    return 0;
}

// Function to sanitize user input
void whimsicalSanitize(char *input, char *output) {
    int index = 0;

    // Loop through each character in the input
    for (int i = 0; i < strlen(input); i++) {
        char currentChar = input[i];
        
        // Only keep alphanumeric characters and spaces
        if (isalnum(currentChar) || currentChar == ' ') {
            output[index++] = currentChar;
        }
    }
    // Null-terminate the sanitized output
    output[index] = '\0';
}

// Function to showcase a chuckle at input
void chuckleAtInput(const char *input) {
    printf("🤔 You've entered something quite curious: \"%s\"\n", input);
    printf("💬 Let's see if we can make it sparkle!\n");
}

// Function to handle excess characters (like the newline from fgets)
void handleExcessCharacters(char *input) {
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0'; // Removing the newline character
    }
}

// Function to print a cheerful message with the sanitized output
void printCheerfulMessage(char *output) {
    if (strlen(output) == 0) {
        printf("😱 Oh dear! It appears that every character was too curious!\n");
    } else {
        printf("✨ Here's your sanitized and delightful string: \"%s\"\n", output);
    }
}