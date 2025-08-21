//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: beginner-friendly
#include <stdio.h>

// Function to print the pixel art
void printSmileyFace() {
    printf("   *****   \n");
    printf(" *       * \n");
    printf("*  O   O  *\n");
    printf("*    ^    *\n");
    printf("*  \\___/  *\n");
    printf(" *       * \n");
    printf("   *****   \n");
}

// Function to create a pixel grid
void createPixelArt(char grid[7][13]) {
    // Clear the grid with spaces
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 13; j++) {
            grid[i][j] = ' ';
        }
    }

    // Draw the smiley face in the grid
    grid[1][2] = '*'; grid[1][3] = '*'; grid[1][4] = '*'; grid[1][5] = '*'; grid[1][6] = '*'; grid[1][7] = '*'; grid[1][8] = '*';
    grid[2][1] = '*'; grid[2][11] = '*';
    grid[3][0] = '*'; grid[3][1] = ' '; grid[3][2] = 'O'; grid[3][3] = ' '; grid[3][4] = ' '; grid[3][5] = ' '; grid[3][6] = 'O'; grid[3][7] = ' '; grid[3][8] = '*';
    grid[4][0] = '*'; grid[4][1] = ' '; grid[4][2] = ' '; grid[4][3] = '^'; grid[4][4] = ' '; grid[4][5] = ' '; grid[4][6] = ' '; grid[4][7] = ' '; grid[4][8] = '*';
    grid[5][0] = '*'; grid[5][1] = ' '; grid[5][2] = ' '; grid[5][3] = '\\'; grid[5][4] = '_'; grid[5][5] = '_'; grid[5][6] = '_'; grid[5][7] = '/'; grid[5][8] = '*';
    grid[6][1] = '*'; grid[6][2] = '*'; grid[6][3] = '*'; grid[6][4] = '*'; grid[6][5] = '*'; grid[6][6] = '*'; grid[6][7] = '*'; grid[6][8] = '*'; grid[6][9] = '*';

    // Fill in the edges
    for (int j = 0; j < 12; j++) {
        grid[0][j] = ' ';
        grid[6][j] = ' ';
    }
}

// Function to display pixel art from the grid
void displayPixelArt(char grid[7][13]) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 13; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char pixelArt[7][13];

    createPixelArt(pixelArt);
    printf("Pixel Art: \n");
    displayPixelArt(pixelArt);

    return 0;
}