//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum string length and ASCII art width
#define MAX_STRING_LENGTH 100
#define ASCII_ART_WIDTH 80

// Function to convert a character to its ASCII art representation
void printCharAsArt(char c) {
    switch (c) {
        case 'A':
        case 'a':
            printf("    /\ \\\n");
            printf("   /  \\\n");
            printf("  /----\\\n");
            printf(" /      \\\n");
            printf("/        \\\n");
            break;
        case 'B':
        case 'b':
            printf("|---\\\n");
            printf("|    |\n");
            printf("|---/\n");
            printf("|    \\ \n");
            printf("|____/\n");
            break;
        case 'C':
        case 'c':
            printf("  ____\n");
            printf(" / ___|\n");
            printf("| |\n");
            printf("| |___\n");
            printf(" \\____|\n");
            break;
        // Add more cases for other characters
        case ' ':
            printf("      \n");
            break;
        default:
            printf("   ?\n");
            break;
    }
}

// Function to print the ASCII art for the input string
void printStringAsArt(const char* str) {
    size_t len = strlen(str);
    for (size_t i = 0; i < len; i++) {
        printCharAsArt(str[i]);
        printf("\n");
    }
}

// Function to take user input and sanitize it
void getUserInput(char* input) {
    printf("Enter a string (max %d characters): ", MAX_STRING_LENGTH - 1);
    fgets(input, MAX_STRING_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0;  // Remove the newline character
}

// Function to center the ASCII art within a specified width
void centerAsciiArt(const char* str) {
    int padding = (ASCII_ART_WIDTH - strlen(str)) / 2;
    for (int i = 0; i < padding; i++) {
        printf(" ");
    }
    printf("%s\n", str);
}

// Main function
int main() {
    char userInput[MAX_STRING_LENGTH];

    // Get user input
    getUserInput(userInput);
    
    // Start producing ASCII art header
    printf("\nASCII Art Representation of Your Input:\n");
    printf("-----------------------------------------\n");

    // Print header for each line
    for (size_t i = 0; i < strlen(userInput); i++) {
        centerAsciiArt(userInput);
        printStringAsArt(userInput);
        printf("-----------------------------------------\n");
    }

    return 0;
}