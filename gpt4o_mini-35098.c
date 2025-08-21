//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16
#define PIXEL '█'
#define EMPTY ' '

void clearScreen() {
    printf("\033[H\033[J");
}

void drawPixelArt(char art[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }
}

void generatePixelArt(char art[HEIGHT][WIDTH]) {
    srand(time(NULL));
    
    // Draw a simple random pattern
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (rand() % 2) {
                art[i][j] = PIXEL;
            } else {
                art[i][j] = EMPTY;
            }
        }
    }

    // Create a simple shape (a heart)
    art[4][10] = PIXEL; art[4][11] = PIXEL;
    art[5][9]  = PIXEL; art[5][12] = PIXEL;
    art[6][8]  = PIXEL; art[6][13] = PIXEL;
    art[7][7]  = PIXEL; art[7][14] = PIXEL;
    art[8][6]  = PIXEL; art[8][15] = PIXEL;
    art[9][5]  = PIXEL; art[9][16] = PIXEL;
    art[10][4] = PIXEL; art[10][17] = PIXEL;
    art[11][3] = PIXEL; art[11][18] = PIXEL;
    art[12][2] = PIXEL; art[12][19] = PIXEL;
    art[13][3] = PIXEL; art[13][18] = PIXEL;
    art[14][4] = PIXEL; art[14][17] = PIXEL;
    art[15][5] = PIXEL; art[15][16] = PIXEL;
    art[15][6] = PIXEL; art[15][15] = PIXEL;
    art[15][7] = PIXEL; art[15][14] = PIXEL;
}

int main() {
    char pixelArt[HEIGHT][WIDTH];

    // Initialize the pixel art array with empty characters
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            pixelArt[i][j] = EMPTY;
        }
    }

    // Generate the pixel art pattern
    generatePixelArt(pixelArt);

    // Clear the screen and display the pixel art
    clearScreen();
    drawPixelArt(pixelArt);

    // End program
    printf("Press Enter to exit...\n");
    getchar();

    return 0;
}