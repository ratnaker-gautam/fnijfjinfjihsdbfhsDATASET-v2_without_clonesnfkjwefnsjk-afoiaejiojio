//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 11
#define HEIGHT 11

void clearScreen() {
    printf("\033[H\033[J");
}

void drawPixelArt(char art[HEIGHT][WIDTH]) {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (art[i][j]) {
                case ' ':
                    printf("  "); // Blank space
                    break;
                case 'O':
                    printf("\033[1;33mO\033[0m "); // Yellow for the face
                    break;
                case 'X':
                    printf("\033[1;36mX\033[0m "); // Cyan for the eyes
                    break;
                case '-':
                    printf("\033[1;34m-\033[0m "); // Blue for the mouth
                    break;
                default:
                    printf("  "); // Default blank
            }
        }
        printf("\n");
    }
}

int main() {
    char pixelArt[HEIGHT][WIDTH] = {
        {' ', ' ', 'O', 'O', ' ', ' ', ' ', 'O', 'O', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', '-', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', 'O', 'O', ' ', ' ', ' ', 'O', 'O', ' ', ' '}
    };

    while (1) {
        drawPixelArt(pixelArt);
        usleep(500000); // 0.5 second delay
    }

    return 0;
}