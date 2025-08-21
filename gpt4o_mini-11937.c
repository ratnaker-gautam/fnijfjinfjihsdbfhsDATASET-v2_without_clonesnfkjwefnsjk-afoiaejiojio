//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 50

void printAsciiArt(char *text, int width, int height) {
    // Create a 2D array to hold ASCII art representation
    char art[MAX_HEIGHT][MAX_WIDTH];
    
    // Initialize art array with spaces
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            art[i][j] = ' ';
        }
    }

    // Create a basic ASCII representation of characters
    for (int i = 0; text[i] != '\0'; i++) {
        int x = (i % width) * 5; // 5 characters wide per letter
        int y = i / width;

        if (y >= height) break; // Don't exceed height limits

        // Basic representations for A, B, C, D, E (and more can be added)
        switch (text[i]) {
            case 'A':
                art[y][x + 1] = '*';
                art[y][x + 2] = '*';
                art[y][x + 3] = '*';
                art[y - 1][x] = '*';
                art[y - 1][x + 4] = '*';
                art[y - 2][x] = '*';
                art[y - 2][x + 4] = '*';
                art[y - 2][x + 1] = '*';
                art[y - 2][x + 2] = '*';
                art[y - 2][x + 3] = '*';
                break;
            case 'B':
                for (int j = 0; j < 3; j++) art[y][x+j] = '*';
                art[y][x+3] = ' ';
                art[y][x+4] = '*';
                for (int j = 0; j < 3; j++) art[y-1][x+j] = '*';
                art[y-1][x+3] = ' ';
                art[y-1][x+4] = '*';
                for (int j = 0; j < 3; j++) art[y-2][x+j] = '*';
                break;
            case 'C':
                for (int j = 0; j < 4; j++) art[y][x+j] = '*';
                for (int j = 0; j < 2; j++) art[y-1+j][x] = '*';
                art[y-2][x] = '*';
                break;
            case 'D':
                for (int j = 0; j < 3; j++) art[y][x+j] = '*';
                art[y][x+3] = ' ';
                for (int j = 0; j < 2; j++) art[y-1-j][x] = '*';
                art[y-2][x] = '*';
                art[y-2][x+3] = '*';
                break;
            case 'E':
                for (int j = 0; j < 4; j++) art[y][x+j] = '*';
                for (int j = 0; j < 3; j++) art[y-1][x+j] = '*';
                art[y-1][x+3] = ' ';
                for (int j = 0; j < 4; j++) art[y-2][x+j] = '*';
                break;
            // Add more characters as needed
            default:
                break;
        }
    }

    // Print the ASCII art
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char inputText[MAX_WIDTH];
    
    printf("Enter text to convert to ASCII art (max %d characters): ", MAX_WIDTH - 1);
    fgets(inputText, sizeof(inputText), stdin);

    // Strip newline character at the end, if any
    size_t len = strlen(inputText);
    if (len > 0 && inputText[len - 1] == '\n') {
        inputText[len - 1] = '\0';
    }

    int width = MAX_WIDTH / 5; // Assuming each character takes 5 spaces
    int height = MAX_HEIGHT;

    printf("\nASCII Art:\n");
    printAsciiArt(inputText, width, height);
    
    return 0;
}