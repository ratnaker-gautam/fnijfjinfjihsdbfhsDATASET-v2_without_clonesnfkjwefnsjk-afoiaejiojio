//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to convert a character to ASCII art representation
void printAsciiArt(char c) {
    switch(c) {
        case 'A':
        case 'a':
            printf("    A    \n");
            printf("   A A   \n");
            printf("  AAAAA  \n");
            printf(" A     A \n");
            printf("A       A\n");
            break;

        case 'B':
        case 'b':
            printf("BBBBB  \n");
            printf("B    B \n");
            printf("BBBBB  \n");
            printf("B    B \n");
            printf("BBBBB  \n");
            break;

        case 'C':
        case 'c':
            printf(" CCCCC \n");
            printf("C      \n");
            printf("C      \n");
            printf("C      \n");
            printf(" CCCCC \n");
            break;

        case 'D':
        case 'd':
            printf("DDDDD  \n");
            printf("D    D \n");
            printf("D    D \n");
            printf("D    D \n");
            printf("DDDDD  \n");
            break;

        // Add more cases for other letters...

        case ' ':
            printf("        \n"); // Space representation
            break;

        default:
            printf("?"); // Unknown character
            break;
    }
}

// Function to convert a string to ASCII art
void stringToAsciiArt(const char *string) {
    for (int i = 0; i < strlen(string); ++i) {
        printAsciiArt(string[i]);
        printf("\n");
    }
}

// Main function
int main() {
    char inputString[100];

    // Display a welcome message
    printf("Welcome to the ASCII Art Generator!\n");
    printf("Enter a string to convert to ASCII art (max 99 characters):\n");

    // Get user input
    if (fgets(inputString, sizeof(inputString), stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(inputString);
        if (len > 0 && inputString[len - 1] == '\n') {
            inputString[len - 1] = '\0';
        }
    }

    // Print the ASCII art representation of the input string
    printf("\nASCII Art Representation:\n");
    stringToAsciiArt(inputString);
    
    return 0;
}