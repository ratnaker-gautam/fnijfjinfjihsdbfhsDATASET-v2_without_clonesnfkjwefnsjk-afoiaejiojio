//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define TOTAL_FRAMES 5

// Function to clear the screen
void clearScreen() {
    printf("\033[H\033[J");
}

// Function to draw the pixel art based on the frame number
void drawFrame(int frame) {
    char pixelArt[HEIGHT][WIDTH];

    // Filling the pixelArt array with different characters based on the frame
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (frame == 0) {
                pixelArt[y][x] = (x + y) % 2 == 0 ? '#' : ' ';
            } else if (frame == 1) {
                pixelArt[y][x] = (x + y) % 3 == 0 ? '*' : ' ';
            } else if (frame == 2) {
                pixelArt[y][x] = (x + y) % 4 == 0 ? '@' : ' ';
            } else if (frame == 3) {
                pixelArt[y][x] = (x + y) % 5 == 0 ? '+' : ' ';
            } else {
                pixelArt[y][x] = (x + y) % 6 == 0 ? 'o' : ' ';
            }
        }
    }

    // Print the pixel art frame
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", pixelArt[y][x]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Animation loop
    while (1) {
        for (int frame = 0; frame < TOTAL_FRAMES; frame++) {
            clearScreen();
            drawFrame(frame);
            usleep(200000); // Sleep for 200ms to control the speed of animation
        }
    }

    return 0;
}