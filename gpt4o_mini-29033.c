//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Function prototypes
void generatePixelArt(char canvas[HEIGHT][WIDTH]);
void printCanvas(char canvas[HEIGHT][WIDTH]);
void clearCanvas(char canvas[HEIGHT][WIDTH]);

int main() {
    char canvas[HEIGHT][WIDTH];

    srand(time(NULL)); // Seed the random number generator

    clearCanvas(canvas);
    generatePixelArt(canvas);
    printCanvas(canvas);

    return 0;
}

void generatePixelArt(char canvas[HEIGHT][WIDTH]) {
    int i, j;

    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            // Generate a random character for the pixel
            int randValue = rand() % 4; // 0-3 for 4 colors
            if (randValue == 0) {
                canvas[i][j] = 'R'; // Red pixel
            } else if (randValue == 1) {
                canvas[i][j] = 'G'; // Green pixel
            } else if (randValue == 2) {
                canvas[i][j] = 'B'; // Blue pixel
            } else {
                canvas[i][j] = 'Y'; // Yellow pixel
            }
        }
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    int i, j;
    
    printf("Pixel Art Canvas:\n");
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf("%c ", canvas[i][j]);
        }
        printf("\n");
    }
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    int i, j;

    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            canvas[i][j] = ' '; // Clear the canvas with spaces
        }
    }
}