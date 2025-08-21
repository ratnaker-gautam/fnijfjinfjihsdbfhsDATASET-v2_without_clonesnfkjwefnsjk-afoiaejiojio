//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printAsciiArt(char *input) {
    // Array of ASCII characters representing letters
    const char *asciiArt[][5] = {
        {"  ##  ", " #  # ", " #  # ", " #### ", " #  # "}, // A
        {" ###  ", " #  # ", " ###  ", " #  # ", " ###  "}, // B
        {"  ##  ", " #    ", " #    ", " #  # ", "  ##  "}, // C
        {" ###  ", " #  # ", " #  # ", " #  # ", " ###  "}, // D
        {" #### ", " #    ", " ###  ", " #    ", " #### "}, // E
        {" #### ", " #    ", " ###  ", " #    ", " #    "}, // F
        {"  ##  ", " #    ", " #  # ", " #  # ", "  ##  "}, // G
        {" #  # ", " #  # ", " #### ", "    # ", "    # "}, // H
        {" ###  ", "  #   ", "  #   ", "  #   ", " ###  "}, // I
        {"   ## ", "    # ", "    # ", " #  # ", "  ##  "}, // J
        {" #  # ", " # #  ", " ##   ", " # #  ", " #  # "}, // K
        {" #    ", " #    ", " #    ", " #    ", " #### "}, // L
        {" #  # ", " ## ##", " #  # ", " #  # ", " #  # "}, // M
        {" #  # ", " ## # ", " # #  ", " # #  ", " #  # "}, // N
        {"  ##  ", " #  # ", " #  # ", " #  # ", "  ##  "}, // O
        {" ##   ", " #  # ", " ###  ", " #    ", " #    "}, // P
        {"  ##  ", " #  # ", " #  # ", " # #  ", "  ##  "}, // Q
        {" ##   ", " #  # ", " ###  ", " # #  ", " #  # "}, // R
        {"  ##  ", " #    ", "  ##  ", "    # ", "  ##  "}, // S
        {" #### ", "  #   ", "  #   ", "  #   ", "  #   "}, // T
        {" #  # ", " #  # ", " #  # ", " #  # ", "  ##  "}, // U
        {" #  # ", " #  # ", " #  # ", "  # # ", "   #  "}, // V
        {" #  # ", " #  # ", " #  # ", " ## ##", " #  # "}, // W
        {" #  # ", " # #  ", "  #   ", " # #  ", " #  # "}, // X
        {" #  # ", " #  # ", "  ##  ", "   #  ", "  #   "}, // Y
        {" #### ", "   #  ", "   #  ", "   #  ", " #### "}, // Z
    };

    // Loop through each character in the input string
    for (int row = 0; row < 5; row++) {
        for (int i = 0; i < strlen(input); i++) {
            char ch = input[i];
            // Convert the character to its corresponding ASCII art
            if (ch >= 'A' && ch <= 'Z') {
                printf("%s ", asciiArt[ch - 'A'][row]);
            } else if (ch >= 'a' && ch <= 'z') {
                printf("%s ", asciiArt[ch - 'a'][row]);
            } else {
                // Print a blank space if the character is not A-Z or a-z
                printf("      ");
            }
        }
        printf("\n");
    }
}

int main() {
    char input[100];

    printf("Enter a string (A-Z, a-z): ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from the input if present
    input[strcspn(input, "\n")] = '\0';

    printf("\nASCII Art Representation:\n");
    printAsciiArt(input);

    return 0;
}