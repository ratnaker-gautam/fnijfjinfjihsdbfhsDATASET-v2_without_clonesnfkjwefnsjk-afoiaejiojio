//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24

// Function to convert a text string to ASCII art
void text_to_ascii_art(const char *text, char *art, int width, int height) {
    // Create a grid of characters to store the ASCII art
    char grid[MAX_HEIGHT][MAX_WIDTH];

    // Initialize the grid to spaces
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    // Convert the text to ASCII art
    int x = 0, y = 0;
    for (int i = 0; i < strlen(text); i++) {
        // Get the ASCII code for the character
        int code = text[i];

        // Convert the ASCII code to a character
        char character = (code >= 32 && code <= 126) ? code : ' ';

        // Place the character in the grid
        grid[y][x] = character;

        // Increment the x and y coordinates
        x++;
        if (x >= width) {
            x = 0;
            y++;
        }
    }

    // Copy the grid to the art buffer
    for (int i = 0; i < height; i++) {
        memcpy(art + i * width, grid[i], width);
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a text string
    if (argc < 2) {
        printf("Usage: %s text\n", argv[0]);
        return 1;
    }

    // Get the text string
    const char *text = argv[1];

    // Create a buffer to store the ASCII art
    char art[MAX_HEIGHT * MAX_WIDTH];

    // Convert the text to ASCII art
    text_to_ascii_art(text, art, MAX_WIDTH, MAX_HEIGHT);

    // Print the ASCII art
    printf("%s\n", art);

    return 0;
}