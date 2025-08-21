//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert a string to ASCII art representation
void printAsciiArt(char *str) {
    char *asciiArt[][5] = {
        {"   ", "   ", "   ", "   ", "   "}, // Space
        {"  #  ", " ##  ", "  #  ", "  #  ", "  #  "}, // A
        {" ##  ", " # # ", " ##  ", " # # ", " ##  "}, // B
        {"  ## ", " #   ", " #   ", " #   ", "  ## "}, // C
        {"  #  ", " ##  ", "  #  ", "  #  ", " ##  "}, // D
        {" ### ", " #   ", " ##  ", " #   ", " ### "}, // E
        {" ### ", " #   ", " ##  ", " #   ", " #   "}, // F
        {"  ## ", " #   ", " # # ", " # # ", "  ## "}, // G
        {" # # ", " # # ", " ### ", " # # ", " # # "}, // H
        {"  #  ", "      ", "  #  ", "      ", "  #  "}, // I
        {"  ## ", "   # ", "   # ", "   # ", " ##  "}, // J
        {" # # ", " ##  ", " #   ", " #   ", " #   "}, // K
        {" #   ", " #   ", " #   ", " #   ", " ### "}, // L
        {" # # ", " ### ", " # # ", " # # ", " # # "}, // M
        {" # # ", " ##  ", " # # ", " # # ", " # # "}, // N
        {"  ## ", " # # ", " # # ", " # # ", "  ## "}, // O
        {" ##  ", " # # ", " ##  ", " #   ", " #   "}, // P
        {"  ## ", " # # ", " # # ", "  ## ", "   # "}, // Q
        {" ##  ", " # # ", " ##  ", " # # ", " # # "}, // R
        {"  ## ", " #   ", "  ## ", "   # ", "  ## "}, // S
        {" ### ", "  #  ", "  #  ", "  #  ", "  #  "}, // T
        {" # # ", " # # ", " # # ", " # # ", "  #  "}, // U
        {" # # ", " # # ", " # # ", " # # ", "  #  "}, // V
        {" # # ", " # # ", " ### ", " # # ", " # # "}, // W
        {" # # ", "  #  ", " ##  ", "  #  ", " # # "}, // X
        {" # # ", "  #  ", "  #  ", "  #  ", "  #  "}, // Y
        {" ### ", "   # ", "  #  ", " #   ", " ### "}, // Z
    };

    int length = strlen(str);
    for (int row = 0; row < 5; row++) {
        for (int i = 0; i < length; i++) {
            char c = str[i];
            int index = c - 'A' + 1; // ASCII A starts the pattern in our table
            if (c == ' ') {
                index = 0; // Space uses index 0
            } else if (c < 'A' || c > 'Z') {
                // If character is out of range, treat it as a space
                index = 0;
            }
            printf("%s ", asciiArt[index][row]);
        }
        printf("\n");
    }
}

int main() {
    char input[256];
    
    printf("Enter a word (A-Z): ");
    fgets(input, sizeof(input), stdin);

    // Clean up input by removing newline at the end
    input[strcspn(input, "\n")] = 0;

    // Validate input to contain only uppercase letters and spaces
    for (int i = 0; i < strlen(input); i++) {
        if ((input[i] < 'A' || input[i] > 'Z') && input[i] != ' ') {
            printf("Invalid character detected! Only uppercase letters and spaces are allowed.\n");
            return 1;
        }
    }

    printAsciiArt(input);
    return 0;
}