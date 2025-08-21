//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a character to its ASCII value
int charToAscii(char c) {
    return (int) c;
}

// Function to create ASCII art representation of a character
void printAsciiArt(char c) {
    int asciiValue = charToAscii(c);
    
    // Example rudimentary ASCII art representation using the ASCII value
    printf("Character: '%c' (ASCII: %d)\n", c, asciiValue);
    
    // Print an art based on ASCII value
    for (int i = 0; i < asciiValue % 10 + 1; i++) {
        for (int j = 0; j < asciiValue / 10; j++) {
            if ((i + j) % 2 == 0) {
                printf("*"); // Print '*' for even conditions
            } else {
                printf(" "); // Print space for odd conditions
            }
        }
        printf("\n");
    }
    printf("\n"); // Extra space after each character's art
}

int main() {
    printf("ASCII Art Generator\n");
    printf("=====================\n\n");

    // Input string from user
    char input[100];
    printf("Enter a string (max 99 characters): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from the end
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    printf("\nGenerating ASCII Art for each character:\n");
    printf("-------------------------------------------------\n");

    // Iterate through each character in the input string
    for (size_t i = 0; i < strlen(input); i++) {
        printAsciiArt(input[i]);
    }

    printf("-------------------------------------------------\n");
    printf("End of ASCII Art Generation\n");
    
    return 0;
}