//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16

void initializeCanvas(char canvas[HEIGHT][WIDTH]);
void displayCanvas(char canvas[HEIGHT][WIDTH]);
void generatePixelArt(char canvas[HEIGHT][WIDTH]);

int main() {
    char canvas[HEIGHT][WIDTH];
    initializeCanvas(canvas);
    generatePixelArt(canvas);
    displayCanvas(canvas);
    return 0;
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' '; // Fill with empty space
        }
    }
}

void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal for aesthetic
    printf("Pixel Art Generator:\n\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

void generatePixelArt(char canvas[HEIGHT][WIDTH]) {
    srand(time(NULL)); // Seed the random number generator

    // Simple pattern generation
    for (int i = 0; i < HEIGHT; i += 2) {
        for (int j = 0; j < WIDTH; j += 2) {
            int pixelType = rand() % 4; // Randomly decide pixel type
            char pixelChar;
            switch (pixelType) {
                case 0: pixelChar = '#'; break; // Solid block
                case 1: pixelChar = '*'; break; // Star
                case 2: pixelChar = '+'; break; // Plus
                case 3: pixelChar = '.'; break; // Dots
            }
            canvas[i][j] = pixelChar; // Place the pixel
            // Fill adjacent pixels
            if (i + 1 < HEIGHT) canvas[i + 1][j] = pixelChar;
            if (j + 1 < WIDTH) canvas[i][j + 1] = pixelChar;
        }
    }
    
    // Create some random decorations
    for (int i = 0; i < HEIGHT; i++) {
        int randomPixel = rand() % WIDTH;
        canvas[i][randomPixel] = 'o'; // Place "o" randomly
    }
}