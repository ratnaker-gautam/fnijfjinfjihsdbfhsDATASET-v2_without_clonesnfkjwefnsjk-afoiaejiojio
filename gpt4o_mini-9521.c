//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
void printASCIIArt(char *input);
void generateArtLine(char character, int repeatCount, FILE *output);
void handleOverflow(int *count, int maxLimit);

// Constants for ASCII art
#define MAX_WIDTH 80
#define MAX_HEIGHT 25

int main() {
    // Buffer for input
    char input[MAX_WIDTH];
    
    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter a string to convert to ASCII art (max %d characters): ", MAX_WIDTH - 1);
    
    // Get user input
    if (fgets(input, MAX_WIDTH, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove newline character at the end
    input[strcspn(input, "\n")] = 0;

    // Generate ASCII art
    printASCIIArt(input);
    return EXIT_SUCCESS;
}

// Function to print ASCII art from input
void printASCIIArt(char *input) {
    int length = strlen(input);
    // Ensure we do not exceed the maximum allowed dimensions
    if (length > MAX_WIDTH) {
        fprintf(stderr, "Input exceeds maximum width!\n");
        return;
    }
    
    printf("\nHere is your ASCII art representation:\n");
    
    // Loop through each character in the input string
    for (int i = 0; i < length; i++) {
        char currentChar = input[i];
        
        // Generate ASCII art based on character
        if (currentChar == ' ') {
            // Handle space
            generateArtLine('.', 3, stdout);  // Replacing space with dots
        } else {
            generateArtLine(currentChar, 5, stdout);
        }
        printf("\n");  // New line for next character
    }
}

// Function to generate a line of ASCII art
void generateArtLine(char character, int repeatCount, FILE *output) {
    int count = 0;
    
    // Print character 'repeatCount' times
    for (count = 0; count < repeatCount; count++) {
        fputc(character, output);
    }
    // Handle line overflow
    handleOverflow(&count, MAX_WIDTH);
}

// Function to handle overflow in character count
void handleOverflow(int *count, int maxLimit) {
    if (*count >= maxLimit) {
        fprintf(stderr, "Warning: Exceeded maximum line length.\n");
    }
}