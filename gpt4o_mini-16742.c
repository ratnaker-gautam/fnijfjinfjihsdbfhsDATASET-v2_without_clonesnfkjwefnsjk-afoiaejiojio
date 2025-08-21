//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define HEIGHT 15
#define WIDTH 30

void clearScreen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void drawHeart(char pixels[HEIGHT][WIDTH]) {
    // Initialize a heart shape in the pixel array
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if ((i == 0 && (j == 12 || j == 13 || j == 14 || j == 15 || j == 16)) ||
                (i == 1 && (j >= 11 && j <= 17)) ||
                (i == 2 && (j >= 10 && j <= 18)) ||
                (i == 3 && (j >= 9 && j <= 19)) ||
                (i == 4 && (j >= 8 && j <= 20)) ||
                (i == 5 && (j >= 7 && j <= 21)) ||
                (i == 6 && (j >= 6 && j <= 22)) ||
                (i == 7 && (j >= 5 && j <= 23)) ||
                (i == 8 && (j >= 6 && j <= 22)) || 
                (i == 9 && (j >= 7 && j <= 21)) ||
                (i == 10 && (j >= 8 && j <= 20)) ||
                (i == 11 && (j >= 9 && j <= 19)) ||
                (i == 12 && (j >= 10 && j <= 18)) ||
                (i == 13 && (j >= 11 && j <= 17)) ||
                (i == 14 && (j >= 12 && j <= 16))) {
                pixels[i][j] = '*';
            } else {
                pixels[i][j] = ' ';
            }
        }
    }
}

void displayArt(char pixels[HEIGHT][WIDTH], int delay) {
    // Display the pixel art in the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", pixels[i][j]);
        }
        printf("\n");
    }
    // Delay to pause for a moment before clearing the screen
    usleep(delay);
}

void animateHeart() {
    // Create a pixel array to store the heart shape
    char pixels[HEIGHT][WIDTH];

    // Animate heart by changing its size
    for (int size = 0; size < 3; size++) {
        clearScreen();
        drawHeart(pixels);
        displayArt(pixels, 500000); // 500 ms delay
    }
}

int main(void) {
    clearScreen(); // Clear the screen initially

    printf("Welcome to the Romantic Pixel Art Generator!\n");
    printf("Here is a beautiful heart shape for you:\n");

    // Animate heart
    animateHeart();

    printf("\nHope this heart brings happiness to your day! :)");
    return 0;
}