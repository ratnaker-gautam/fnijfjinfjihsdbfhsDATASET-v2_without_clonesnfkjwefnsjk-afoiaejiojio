//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 16
#define HEIGHT 16

void drawPixelArt(char art[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }
}

void initializeArt(char art[HEIGHT][WIDTH]) {
    // Set the background and the eyes
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art[i][j] = ' '; // Background is space
        }
    }
    
    // Draw the "surprised" face
    // Eyes
    art[4][4] = 'O'; // Left eye
    art[4][11] = 'O'; // Right eye
    // Mouth
    art[8][5] = '_'; // Start of mouth
    art[8][10] = '_'; // End of mouth
    art[9][5] = '\\'; // Left part of the mouth
    art[9][10] = '/'; // Right part of the mouth
    art[10][5] = '/'; // Bottom left corner
    art[10][10] = '\\'; // Bottom right corner
    // Face outline
    for (int i = 1; i < 15; i++) {
        art[1][i] = '-'; // Top outline
        art[14][i] = '-'; // Bottom outline
        art[i][1] = '|'; // Left outline
        art[i][14] = '|'; // Right outline
    }
    // Corners
    art[1][1] = art[1][14] = art[14][1] = art[14][14] = '+'; // Corners
}

int main() {
    char pixelArt[HEIGHT][WIDTH];
    
    initializeArt(pixelArt);
    
    printf("Surprised Face Pixel Art:\n");
    drawPixelArt(pixelArt);
    
    return 0;
}