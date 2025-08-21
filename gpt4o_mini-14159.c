//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

void initializeCanvas(char canvas[HEIGHT][WIDTH]);
void generatePixelArt(char canvas[HEIGHT][WIDTH]);
void printCanvas(char canvas[HEIGHT][WIDTH]);

int main() {
    char canvas[HEIGHT][WIDTH];

    // Seed for random number generation
    srand(time(NULL));

    // Initialize the canvas
    initializeCanvas(canvas);

    // Generate pixel art
    generatePixelArt(canvas);

    // Print the pixel art
    printCanvas(canvas);

    return 0;
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' '; // Fill the canvas with spaces
        }
    }
}

void generatePixelArt(char canvas[HEIGHT][WIDTH]) {
    int numShapes = (rand() % 5) + 3; // Random number of shapes between 3 and 7

    for (int shape = 0; shape < numShapes; shape++) {
        int centerX = rand() % WIDTH; // Random X coordinate for the shape
        int centerY = rand() % HEIGHT; // Random Y coordinate for the shape
        int size = (rand() % 3) + 1; // Random size between 1 and 3

        // Choose a random character for the shape
        char pixelChar = "♠♥♦♣"[rand() % 4];

        // Draw the shape
        for (int y = -size; y <= size; y++) {
            for (int x = -size; x <= size; x++) {
                if (x*x + y*y <= size*size) {  // Circle equation
                    int drawX = centerX + x;
                    int drawY = centerY + y;
                    if (drawX >= 0 && drawX < WIDTH && drawY >= 0 && drawY < HEIGHT) {
                        canvas[drawY][drawX] = pixelChar; 
                    }
                }
            }
        }
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", canvas[i][j]);
        }
        printf("\n");
    }
}