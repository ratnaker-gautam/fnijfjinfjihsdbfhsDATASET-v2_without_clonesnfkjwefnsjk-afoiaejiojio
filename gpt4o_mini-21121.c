//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Function to generate a random color
char randomColor() {
    char colors[] = {'@', '#', '$', '%', '&', '*', '+', '-', '=', '~', '.'};
    return colors[rand() % (sizeof(colors) / sizeof(colors[0]))];
}

// Function to create a pixel art structure
void createPixelArt(char pixelArt[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixelArt[i][j] = randomColor();
        }
    }
}

// Function to print the pixel art
void printPixelArt(char pixelArt[HEIGHT][WIDTH]) {
    printf("\nYour Pixel Art:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", pixelArt[i][j]);
        }
        printf("\n");
    }
}

// Function to create a simple frame effect
void createFrame(char pixelArt[HEIGHT][WIDTH]) {
    for (int i = 0; i < WIDTH; i++) {
        pixelArt[0][i] = '#'; // Top border
        pixelArt[HEIGHT - 1][i] = '#'; // Bottom border
    }
    for (int i = 0; i < HEIGHT; i++) {
        pixelArt[i][0] = '#'; // Left border
        pixelArt[i][WIDTH - 1] = '#'; // Right border
    }
}

// Function to add a smiley face
void addSmileyFace(char pixelArt[HEIGHT][WIDTH]) {
    pixelArt[3][5] = 'o'; // Left eye
    pixelArt[3][14] = 'o'; // Right eye
    pixelArt[6][5] = '_'; // Mouth start
    pixelArt[6][6] = '_';
    pixelArt[6][7] = '_';
    pixelArt[6][8] = '_';
    pixelArt[6][9] = '_';
    pixelArt[6][10] = '_';
    pixelArt[6][11] = '_';
    pixelArt[6][12] = '_'; // Mouth end

    pixelArt[7][5] = '.'; // Left part of the mouth
    pixelArt[7][14] = '.'; // Right part of the mouth
}

// Main function
int main() {
    srand(time(NULL));
    char pixelArt[HEIGHT][WIDTH];

    createPixelArt(pixelArt);
    createFrame(pixelArt);
    addSmileyFace(pixelArt);
    printPixelArt(pixelArt);

    return 0;
}