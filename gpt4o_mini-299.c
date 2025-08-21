//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define CHAR_WIDTH 5
#define CHAR_HEIGHT 7

// The ASCII art representations of characters A to Z
const char *asciiArt[26][CHAR_HEIGHT] = {
    {"  #  ", " # # ", "#####", "#   #", "#   #", "#   #", "#   #"}, // A
    {"#### ", "#   #", "#### ", "#   #", "#   #", "#### ", "     "}, // B
    {" ####", "#    ", "#    ", "#    ", "#    ", " ####", "     "}, // C
    {"#### ", "#   #", "#   #", "#   #", "#   #", "#### ", "     "}, // D
    {"#####", "#    ", "#### ", "#    ", "#    ", "#####", "     "}, // E
    {"#####", "#    ", "#### ", "#    ", "#    ", "#    ", "     "}, // F
    {" ####", "#    ", "#    ", "#  ##", "#   #", " ####", "     "}, // G
    {"#   #", "#   #", "#####", "#   #", "#   #", "#   #", "     "}, // H
    {"  #  ", "  #  ", "  #  ", "  #  ", "  #  ", "  #  ", "     "}, // I
    {"    #", "    #", "    #", "    #", "#   #", " ####", "     "}, // J
    {"#   #", "#  # ", "##   ", "# #  ", "#  # ", "#   #", "     "}, // K
    {"#    ", "#    ", "#    ", "#    ", "#    ", "#####", "     "}, // L
    {"#   #", "## ##", "# # #", "#   #", "#   #", "#   #", "     "}, // M
    {"#   #", "##  #", "# # #", "#  ##", "#   #", "#   #", "     "}, // N
    {"  ## ", "#   #", "#   #", "#   #", "#   #", "  ## ", "     "}, // O
    {"#### ", "#   #", "#### ", "#    ", "#    ", "#    ", "     "}, // P
    {" ####", "#   #", "#   #", "#   #", "#  ##", " ## #", "     "}, // Q
    {"#### ", "#   #", "#### ", "#   #", "#  # ", "#   #", "     "}, // R
    {" ####", "#    ", "#    ", " ### ", "    #", " ####", "     "}, // S
    {"#####", "  #  ", "  #  ", "  #  ", "  #  ", "  #  ", "     "}, // T
    {"#   #", "#   #", "#   #", "#   #", "#   #", " ## #", "     "}, // U
    {"#   #", "#   #", "#   #", " # # ", "  #  ", "  #  ", "     "}, // V
    {"#   #", "#   #", "#   #", "# # #", "## ##", "#   #", "     "}, // W
    {"#   #", "#   #", " # # ", " ##  ", "#   #", "#   #", "     "}, // X
    {"#   #", "#   #", " # # ", "  #  ", "  #  ", "  #  ", "     "}, // Y
    {"#####", "   # ", "  #  ", " #   ", "#    ", "#####", "     "}  // Z
};

// Function to generate ASCII art from a string
void generateAsciiArt(const char *input) {
    // Ensure input is in uppercase
    char upperInput[MAX_INPUT_SIZE];
    int len = strlen(input);
    for (int i = 0; i < len; i++) {
        upperInput[i] = (input[i] >= 'a' && input[i] <= 'z') ? (input[i] - 'a' + 'A') : input[i];
    }
    upperInput[len] = '\0';

    // Loop through each character in input
    for (int row = 0; row < CHAR_HEIGHT; row++) {
        for (int i = 0; i < len; i++) {
            char ch = upperInput[i];
            if (ch >= 'A' && ch <= 'Z') {
                printf("%s ", asciiArt[ch - 'A'][row]);
            } else if (ch == ' ') {
                printf("     "); // Space between letters
            } else {
                printf("     "); // For any unhandled characters
            }
        }
        printf("\n");
    }
}

// Main function to take input and display ASCII art
int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a string to convert to ASCII art (max 1023 characters): ");
    if (fgets(input, MAX_INPUT_SIZE, stdin) != NULL) {
        // Remove the newline character from input
        input[strcspn(input, "\n")] = 0;

        printf("\nASCII Art Representation:\n");
        generateAsciiArt(input);
    } else {
        printf("Error reading input!\n");
    }

    return 0;
}