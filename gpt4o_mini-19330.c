//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100
#define ASCII_ART_WIDTH 70
#define ASCII_ART_HEIGHT 20

void displayAsciiArt(const char *str) {
    // Create a 2D array to hold the ASCII representation
    char asciiArt[ASCII_ART_HEIGHT][ASCII_ART_WIDTH + 1];

    // Initialize the ASCII Art with spaces
    for (int i = 0; i < ASCII_ART_HEIGHT; i++) {
        for (int j = 0; j < ASCII_ART_WIDTH; j++) {
            asciiArt[i][j] = ' ';
        }
        asciiArt[i][ASCII_ART_WIDTH] = '\0';
    }

    // Create a simple ASCII representation using the characters from the input string
    for (int i = 0; str[i] != '\0' && i < ASCII_ART_WIDTH; i++) {
        // Use the ASCII character as the representation in the art
        for (int j = 0; j < ASCII_ART_HEIGHT; j++) {
            if (j % 2 == 0) { // Even rows show the character
                asciiArt[j][i] = str[i];
            } else { // Odd rows show a space
                asciiArt[j][i] = ' ';
            }
        }
    }

    // Display the ASCII Art
    for (int i = 0; i < ASCII_ART_HEIGHT; i++) {
        printf("%s\n", asciiArt[i]);
    }
}

int main() {
    char input[MAX_STRING_LENGTH];

    printf("Welcome to the C Text to ASCII Art Generator!\n");
    printf("Please enter a string (up to %d characters): ", MAX_STRING_LENGTH - 1);
    fgets(input, MAX_STRING_LENGTH, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = 0;

    // Check if there's any input
    if (strlen(input) == 0) {
        printf("You entered an empty string! Please provide some text.\n");
        return 1;
    }

    // Display the generated ASCII Art
    displayAsciiArt(input);

    return 0;
}