//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: systematic
#include <stdio.h>
#include <string.h>

#define MAX_LEN 1024
#define ASCII_HEIGHT 7
#define ALPHABET_SIZE 26

// ASCII art representation for each character
const char *asciiArt[ALPHABET_SIZE] = {
    "  _  \n | | \n | | \n |_| \n     \n     \n     ",  // A
    " _   \n| |  \n| |  \n|_|  \n     \n     \n     ",  // B
    "     \n  _  \n / | \n| | \n \\_/ \n     \n     ",  // C
    " _   \n| |  \n| |  \n|_|  \n     \n     \n     ",  // D
    "  \n_  \n|  \n|_ \n   \n   \n   ",  // E
    "   \n _ \n|  \n|_ \n   \n   \n   ",  // F
    "  _ \n / | \n| | \n| | \n \\_/ \n     \n     ",  // G
    "    \n|\\ \n|/ \n|_| \n    \n    \n    ",  // H
    "    \n  | \n  | \n  | \n    \n    \n    ",  // I
    "      \n    / \n   /  \n  |   \n  \\__/ \n     \n     ",  // J
    "    \n|\\   \n| \\  \n|  | \n\\_|  \n     \n     ",  // K
    "    \n|   \n|   \n|___\n    \n    ",  // L
    "    \n|\\ |  \n| \\|  \n|  |  \n     \n     \n     ",  // M
    "    \n|\\ |   \n| \\|   \n|  |   \n     \n     \n     ",  // N
    "    \n _  \n| | \n| | \n \\_/ \n     \n     ",  // O
    "  \n _ \n| | \n|_| \n   \n   \n   ",  // P
    "  _  \n| | \n| | \n \\ \\_/ \n     \n     \n     ",  // Q
    "  \n _ \n| | \n|_| \n|  \n   \n   ",  // R
    "  _  \n  /  \n|   \n \\_/ \n     \n     \n     ",  // S
    "     \n| |  \n| |  \n|_|  \n     \n     \n     ",  // T
    "     \n | \n | \n | \n_|_\n     \n     ",  // U
    "    \n \\  \n  |  \n  |/ \n  \\  \n    ",  // V
    "   \n|\\   \n| \\  \n|  |  \n     \n     \n     ",  // W
    "    \n|\\   \n| \\  \n|  | \n    \n    \n    ",  // X
    "     \n  |  \n  |  \n\\/ \n     \n     \n     ",  // Y
    "    \n _  \n| | \n|_| \n     \n     \n     ",  // Z
};

// Function to print a character in ASCII art
void printCharInASCII(char c) {
    if (c >= 'A' && c <= 'Z') {
        int index = c - 'A';
        printf("%s\n", asciiArt[index]);
    } else if (c >= 'a' && c <= 'z') {
        int index = c - 'a';
        printf("%s\n", asciiArt[index]);
    } else if (c == ' ') {
        printf("\n\n\n\n\n\n\n");  // Space
    } else {
        printf("Character '%c' not supported in ASCII art.\n", c);
    }
}


// Function to convert text to ASCII art
void textToASCIIArt(const char *text) {
    size_t len = strlen(text);
    for (size_t i = 0; i < len; i++) {
        printCharInASCII(text[i]);
    }
}

int main() {
    char inputText[MAX_LEN];

    printf("Enter text to convert to ASCII art (uppercase and lowercase letters only): ");
    if (fgets(inputText, sizeof(inputText), stdin) != NULL) {
        // Remove the newline character from the input
        inputText[strcspn(inputText, "\n")] = 0;
        printf("\nASCII Art Representation:\n");
        textToASCIIArt(inputText);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}