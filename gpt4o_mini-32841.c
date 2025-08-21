//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PIXEL_CHAR '#'

void drawPixelArt(char art[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", art[y][x]);
        }
        printf("\n");
    }
}

void clearCanvas(char art[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            art[y][x] = ' ';
        }
    }
}

void createHeart(char art[HEIGHT][WIDTH]) {
    // Draw heart shape with ASCII art
    art[5][12] = PIXEL_CHAR;
    art[5][13] = PIXEL_CHAR;
    art[4][11] = PIXEL_CHAR;
    art[4][14] = PIXEL_CHAR;
    art[3][10] = PIXEL_CHAR;
    art[3][15] = PIXEL_CHAR;
    art[2][9] = PIXEL_CHAR;
    art[2][16] = PIXEL_CHAR;
    art[1][8] = PIXEL_CHAR;
    art[1][17] = PIXEL_CHAR;
    art[0][7] = PIXEL_CHAR;
    art[0][18] = PIXEL_CHAR;
    art[1][9] = PIXEL_CHAR;
    art[1][15] = PIXEL_CHAR;
    art[2][10] = PIXEL_CHAR;
    art[2][14] = PIXEL_CHAR;
    art[3][11] = PIXEL_CHAR;
    art[3][13] = PIXEL_CHAR;
    art[4][12] = PIXEL_CHAR;
}

void createTree(char art[HEIGHT][WIDTH]) {
    // Draw a simple tree with ASCII art
    art[15][10] = PIXEL_CHAR;
    art[14][9] = PIXEL_CHAR;
    art[14][10] = PIXEL_CHAR;
    art[14][11] = PIXEL_CHAR;
    art[13][8] = PIXEL_CHAR;
    art[13][9] = PIXEL_CHAR;
    art[13][10] = PIXEL_CHAR;
    art[13][11] = PIXEL_CHAR;
    art[13][12] = PIXEL_CHAR;
    art[12][7] = PIXEL_CHAR;
    art[12][8] = PIXEL_CHAR;
    art[12][9] = PIXEL_CHAR;
    art[12][10] = PIXEL_CHAR;
    art[12][11] = PIXEL_CHAR;
    art[12][12] = PIXEL_CHAR;
    art[12][13] = PIXEL_CHAR;
    art[11][6] = PIXEL_CHAR;
    art[11][7] = PIXEL_CHAR;
    art[11][8] = PIXEL_CHAR;
    art[11][9] = PIXEL_CHAR;
    art[11][10] = PIXEL_CHAR;
    art[11][11] = PIXEL_CHAR;
    art[11][12] = PIXEL_CHAR;
    art[11][13] = PIXEL_CHAR;
    art[10][5] = PIXEL_CHAR;
    art[10][6] = PIXEL_CHAR;
    art[10][7] = PIXEL_CHAR;
    art[10][8] = PIXEL_CHAR;
    art[10][9] = PIXEL_CHAR;
    art[10][10] = PIXEL_CHAR;
    art[10][11] = PIXEL_CHAR;
    art[10][12] = PIXEL_CHAR;
    art[10][13] = PIXEL_CHAR;
    art[10][14] = PIXEL_CHAR;
}

void createSmiley(char art[HEIGHT][WIDTH]) {
    // Draw a simple smiley face
    art[5][2] = PIXEL_CHAR;   // Left eye
    art[5][5] = PIXEL_CHAR;   // Right eye
    art[6][3] = PIXEL_CHAR;   // Mouth Left
    art[6][4] = PIXEL_CHAR;   // Mouth Middle
    art[6][5] = PIXEL_CHAR;   // Mouth Right
    for (int i = 1; i < 8; i++) {
        art[i][1] = PIXEL_CHAR; // Left border
        art[i][6] = PIXEL_CHAR; // Right border
    }
    for (int i = 1; i < 7; i++) {
        art[0][i] = PIXEL_CHAR; // Top border
        art[7][i] = PIXEL_CHAR; // Bottom border
    }
}

int main() {
    char pixelArt[HEIGHT][WIDTH];

    clearCanvas(pixelArt);
    createHeart(pixelArt);
    drawPixelArt(pixelArt);
    printf("\n");

    clearCanvas(pixelArt);
    createTree(pixelArt);
    drawPixelArt(pixelArt);
    printf("\n");

    clearCanvas(pixelArt);
    createSmiley(pixelArt);
    drawPixelArt(pixelArt);
    
    return 0;
}