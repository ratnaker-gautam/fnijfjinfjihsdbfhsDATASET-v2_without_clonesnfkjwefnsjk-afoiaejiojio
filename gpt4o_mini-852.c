//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to get the ASCII values of characters in the input string
void getASCIIValues(char *input, int *asciiValues, int *length) {
    *length = strlen(input);
    for (int i = 0; i < *length; i++) {
        asciiValues[i] = (int)input[i];
    }
}

// Function to generate ASCII art based on ASCII values
void generateASCIIArt(int *asciiValues, int length) {
    for (int i = 0; i < length; i++) {
        int value = asciiValues[i];
        printf("Character: '%c' | ASCII: %3d | Art: ", (char)value, value);
        
        // Create a simple representation of the character in ASCII art
        for (int j = 0; j < value / 10; j++) {
            printf("#"); // Use # for each ten
        }
        for (int j = 0; j < value % 10; j++) {
            printf("*"); // Use * for the remainder
        }
        printf("\n");
    }
}

// Main function
int main() {
    char input[256];
    int asciiValues[256];
    int length;

    // Get user input
    printf("Enter a string to be converted into ASCII art: ");
    fgets(input, sizeof(input), stdin);
    // Remove trailing newline character from input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Get ASCII values
    getASCIIValues(input, asciiValues, &length);

    // Generate ASCII art
    printf("\nGenerating ASCII art:\n");
    generateASCIIArt(asciiValues, length);

    return 0;
}