//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

// Define a mapping for ASCII characters to their ASCII art representation
#define MAX_WIDTH 8
#define MAX_HEIGHT 5
const char *asciiArt[128][MAX_HEIGHT] = {
    {' ', ' ', ' ', ' ', ' '}, // space
    {'#', '#', '#', '#', '#'}, // representation of ASCII 1
    {'#', '#', '#', '#', '#'}, // representation of ASCII 2
    // ... add more mappings for ASCII characters here ...
    {'#', '#', '#', '#', '#'}, // representation of ASCII 127
};

// Function to initialize the ASCII art mapping
void initializeAsciiArt() {
    // Initialize ASCII art for 'A'
    asciiArt['A'][0] = "   ##   ";
    asciiArt['A'][1] = "  #  #  ";
    asciiArt['A'][2] = " ###### ";
    asciiArt['A'][3] = " #    # ";
    asciiArt['A'][4] = " #    # ";

    // Initialize ASCII art for 'B'
    asciiArt['B'][0] = " #####  ";
    asciiArt['B'][1] = " #    # ";
    asciiArt['B'][2] = " #####  ";
    asciiArt['B'][3] = " #    # ";
    asciiArt['B'][4] = " #####  ";

    // Initialize ASCII art for 'C'
    asciiArt['C'][0] = "  ####  ";
    asciiArt['C'][1] = " #      ";
    asciiArt['C'][2] = " #      ";
    asciiArt['C'][3] = " #      ";
    asciiArt['C'][4] = "  ####  ";

    // Continue for other characters as needed
}

// Function to print the ASCII art for a given character
void printAsciiArt(char ch) {
    if (ch < 0 || ch > 127) {
        printf("Character not supported.\n");
        return;
    }
    
    for (int i = 0; i < MAX_HEIGHT; ++i) {
        printf("%s\n", asciiArt[ch][i]);
    }
}

// Function to print the ASCII art for a given string
void printStringAsciiArt(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        printAsciiArt(str[i]);
        printf("\n"); // Add a newline between characters
    }
}

// Main function to run the ASCII art generator
int main() {
    char input[100];
    printf("Enter a string to convert to ASCII art: ");
    fgets(input, sizeof(input), stdin);

    // Removing trailing newline from fgets
    input[strcspn(input, "\n")] = '\0';

    initializeAsciiArt();  // Set up ASCII art representations
    printStringAsciiArt(input); // Print ASCII art of the input string

    return 0;
}