//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ASCII_WIDTH 8
#define ASCII_HEIGHT 8

// Define the ASCII art representations for characters
const char *asciiArt[128][ASCII_HEIGHT] = {
    ['A'] = {"  *  ",
              " * * ",
              "*****",
              "*   *",
              "*   *",
              "     ",
              "     ",
              "     "}, 
    ['B'] = {"**** ",
              "*   *",
              "**** ",
              "*   *",
              "**** ",
              "     ",
              "     ",
              "     "},
    // Add representations for other characters as needed
    
    [' '] = {"      ",
              "      ",
              "      ",
              "      ",
              "      ",
              "      ",
              "      ",
              "      "}
};

// Function to print the ASCII art for a given character
void printAsciiChar(char ch) {
    if (ch < 0 || ch >= 128) {
        return; // out of bounds
    }
    for (int i = 0; i < ASCII_HEIGHT; i++) {
        printf("%s\n", asciiArt[ch][i]);
    }
}

// Function to convert text to ASCII art
void textToAsciiArt(const char *text) {
    int len = strlen(text);
    for (int i = 0; i < ASCII_HEIGHT; i++) {
        for (int j = 0; j < len; j++) {
            char ch = text[j];
            if (ch < 0 || ch >= 128) {
                continue; // Skip out-of-bounds characters
            }
            // Print the corresponding line of the character's ASCII art
            printf("%s ", asciiArt[ch][i]);
        }
        printf("\n");
    }
}

int main() {
    char text[256];
    
    printf("Enter text to convert to ASCII art: ");
    fgets(text, sizeof(text), stdin);
    
    // Remove newline character if present
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[len - 1] = '\0';
    }
    
    // Generate and print the ASCII art
    textToAsciiArt(text);
    
    return 0;
}