//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 100
#define MAX_ROW_HEIGHT 5

const char *ascii_art_map[95][MAX_ROW_HEIGHT] = {
    {"  ##  ", " #  # ", " #  # ", " #### ", " #  # "}, // A
    {" ###  ", " #  # ", " ###  ", " #  # ", " ###  "}, // B
    {"  ##  ", " #  # ", " #    ", " #  # ", "  ##  "}, // C
    {" ###  ", " #  # ", " #  # ", " #  # ", " ###  "}, // D
    {" #### ", " #    ", " ###  ", " #    ", " #### "}, // E
    {" #### ", " #    ", " ###  ", " #    ", " #    "}, // F
    {"  ##  ", " #    ", " #  # ", " #  # ", "  ### "}, // G
    {" #  # ", " #  # ", " #### ", " #  # ", " #  # "}, // H
    {"  ### ", "   #  ", "   #  ", "   #  ", "  ### "}, // I
    {"   ## ", "    # ", "    # ", " #  # ", "  ##  "}, // J
    {" #  # ", " # #  ", " ##   ", " # #  ", " #  # "}, // K
    {" #    ", " #    ", " #    ", " #    ", " #### "}, // L
    {" #  # ", " ## ##", " # # #", " #  # ", " #  # "}, // M
    {" #  # ", " ## ##", " # # #", " #  # ", " #  # "}, // N
    {"  ##  ", " #  # ", " #  # ", " #  # ", "  ##  "}, // O
    {" ###  ", " #  # ", " ###  ", " #    ", " #    "}, // P
    {"  ##  ", " #  # ", " #  # ", " # #  ", "  ##  "}, // Q
    {" ###  ", " #  # ", " ###  ", " # #  ", " #  # "}, // R
    {"  ##  ", " #  # ", "  ##  ", "    # ", "  ##  "}, // S
    {" #####", "   #  ", "   #  ", "   #  ", "   #  "}, // T
    {" #  # ", " #  # ", " #  # ", " #  # ", "  ##  "}, // U
    {" #   #", " #   #", "  # # ", "   #  ", "   #  "}, // V
    {" #   #", " #   #", " # # #", " ## ##", " #   #"}, // W
    {" #   #", "  # # ", "   #  ", "  # # ", " #   #"}, // X
    {" #   #", "  # # ", "   #  ", "   #  ", "   #  "}, // Y
    {" #####", "    # ", "   #  ", "  #   ", " #####"}, // Z
};

void printAsciiArt(const char *text) {
    int length = strlen(text);
    
    // Allocate space for each row of the output
    char output[MAX_ROW_HEIGHT][MAX_TEXT_LENGTH * 7]; // 7 columns for each character (6 for art + 1 for space)
    // Initialize to zero
    for (int i = 0; i < MAX_ROW_HEIGHT; i++) {
        memset(output[i], ' ', sizeof(output[i]));
        output[i][0] = '\0'; // Ensure it starts as an empty string
    }

    // Process each character
    for (int i = 0; i < length; i++) {
        char c = text[i];
        if (c >= 32 && c <= 126) { // Printable ASCII range
            for (int row = 0; row < MAX_ROW_HEIGHT; row++) {
                strcat(output[row], ascii_art_map[c - 32][row]); // Add ASCII art for this row
                if (i < length - 1) {
                    strcat(output[row], " "); // Add space between characters
                }
            }
        }
    }

    // Print the constructed output
    for (int i = 0; i < MAX_ROW_HEIGHT; i++) {
        printf("%s\n", output[i]);
    }
}

int main() {
    char input[MAX_TEXT_LENGTH];

    printf("Enter text to generate ASCII art (max %d characters): ", MAX_TEXT_LENGTH - 1);
    fgets(input, MAX_TEXT_LENGTH, stdin);
    
    // Remove newline character from input if present
    input[strcspn(input, "\n")] = '\0';

    printAsciiArt(input);

    return 0;
}