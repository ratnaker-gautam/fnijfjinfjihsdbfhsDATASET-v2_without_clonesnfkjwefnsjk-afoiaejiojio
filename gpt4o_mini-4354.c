//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_INPUT_SIZE 100
#define ASCII_MAX 127

// Function to convert a character to its ASCII representation
void charToAscii(char ch) {
    printf("%c: %d\n", ch, (int)ch);
}

// Function to generate ASCII art for the given string
void asciiArt(char *str) {
    printf("Generating ASCII art for: \"%s\"\n", str);
    for (int i = 0; str[i] != '\0'; i++) {
        printf("   ______  \n");
        printf("  /      \\ \n");
        printf(" |  %c   |  \n", str[i]);
        printf("  \\______/ \n");
        printf("     |      \n");
        printf("     |  %d   \n\n", (int)str[i]);
    }
}

// Main function to drive the program
int main() {
    char input[MAX_INPUT_SIZE];

    printf("Welcome to the ASCII Art Generator! 🎨🤖\n");
    printf("Please enter a string (up to %d characters): ", MAX_INPUT_SIZE - 1);
    
    // Get the user's input
    fgets(input, MAX_INPUT_SIZE, stdin);
    
    // Remove the trailing newline character from the input
    input[strcspn(input, "\n")] = 0;

    // Funny disclaimer
    printf("\nDISCLAIMER: If your string looks ugly, it's not our fault! 😂\n");

    // Generate ASCII art for the input string
    asciiArt(input);

    // ASCII conversion for each character
    printf("\nLet's see the ASCII values of your string: \n");
    for (int i = 0; i < strlen(input); i++) {
        charToAscii(input[i]);
    }

    printf("\nThank you for using the ASCII Art Generator! Remember, art is subjective and opinions vary. 😜\n");
    return 0;
}