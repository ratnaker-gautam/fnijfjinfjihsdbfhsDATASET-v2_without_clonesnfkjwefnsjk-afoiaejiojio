//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 20
#define CHAR_MAPPING_SIZE 256

// ASCII art character mapping
char *asciiArtMapping[CHAR_MAPPING_SIZE];

// Function to initialize ASCII mapping
void initializeMapping() {
    // Characters 32 to 126 mapped to their approximate ASCII art equivalent
    // For simplicity, only a few characters have corresponding ASCII art here
    asciiArtMapping[' '] = " ";
    asciiArtMapping['*'] = " * ";
    asciiArtMapping['H'] = " H ";
    asciiArtMapping['e'] = " e ";
    asciiArtMapping['l'] = " l ";
    asciiArtMapping['o'] = " o ";
    asciiArtMapping['W'] = " W ";
    asciiArtMapping['r'] = " r ";
    asciiArtMapping['d'] = " d ";
    asciiArtMapping['!'] = " ! ";
    asciiArtMapping['\0'] = "\0"; // Null terminator
}

// Function to print the ASCII art representation of a string
void printAsciiArt(const char *input) {
    int length = strlen(input);
    char output[MAX_WIDTH][MAX_HEIGHT];
    memset(output, 0, sizeof(output));

    // Generate ASCII art representation
    for (int i = 0; i < length; i++) {
        if (input[i] >= 0 && input[i] < CHAR_MAPPING_SIZE && asciiArtMapping[input[i]] != NULL) {
            // Using a pointer for the mapped value to collect characters
            char *artChar = asciiArtMapping[input[i]];
            
            // Calculate position
            int position = i * 4; // Space between characters
            for (int j = 0; artChar[j] != '\0'; j++, position++) {
                // Check for overflow
                if (position < MAX_WIDTH) {
                    output[position % MAX_WIDTH][0] = artChar[j]; // Single row for simplicity
                }
            }
        }
    }

    // Print the resulting ASCII art canvas
    for (int i = 0; i < MAX_WIDTH; i++) {
        if (output[i][0] != '\0') {
            printf("%c", output[i][0]);
        }
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the ASCII art character mapping
    initializeMapping();

    char input[MAX_WIDTH];

    // User prompt
    printf("Enter a string to convert to ASCII art (max %d characters):\n", MAX_WIDTH - 1);
    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if necessary
        input[strcspn(input, "\n")] = 0; // Stripping the trailing newline
        printf("Your input converted to ASCII art:\n");
        printAsciiArt(input);
    } else {
        fprintf(stderr, "Input error.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}