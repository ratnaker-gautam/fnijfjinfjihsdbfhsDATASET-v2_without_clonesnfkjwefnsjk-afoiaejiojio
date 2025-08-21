//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 10

void drawHeart(char canvas[HEIGHT][WIDTH]) {
    // Initialize the canvas with spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }

    // Draw heart shape using asterisks
    // The heart shape would roughly fit in a 20x10 grid
    canvas[2][6] = '*'; canvas[2][7] = '*'; canvas[2][8] = '*'; canvas[2][9] = '*';
    canvas[3][5] = '*'; canvas[3][6] = '*'; canvas[3][7] = '*'; canvas[3][8] = '*'; canvas[3][9] = '*';
    canvas[4][4] = '*'; canvas[4][5] = '*'; canvas[4][6] = '*'; canvas[4][7] = '*'; canvas[4][8] = '*'; canvas[4][9] = '*'; canvas[4][10] = '*';
    canvas[5][3] = '*'; canvas[5][4] = '*'; canvas[5][5] = '*'; canvas[5][6] = '*'; canvas[5][7] = '*'; canvas[5][8] = '*'; canvas[5][9] = '*'; canvas[5][10] = '*'; canvas[5][11] = '*';
    canvas[6][2] = '*'; canvas[6][3] = '*'; canvas[6][4] = '*'; canvas[6][5] = '*'; canvas[6][6] = '*'; canvas[6][7] = '*'; canvas[6][8] = '*'; canvas[6][9] = '*'; canvas[6][10] = '*'; canvas[6][11] = '*';
    canvas[7][1] = '*'; canvas[7][2] = '*'; canvas[7][3] = '*'; canvas[7][4] = '*'; canvas[7][5] = '*'; canvas[7][6] = '*'; canvas[7][7] = '*'; canvas[7][8] = '*'; canvas[7][9] = '*'; canvas[7][10] = '*'; canvas[7][11] = '*'; canvas[7][12] = '*';
    canvas[8][0] = '*'; canvas[8][1] = '*'; canvas[8][2] = '*'; canvas[8][3] = '*'; canvas[8][4] = '*'; canvas[8][5] = '*'; canvas[8][6] = '*'; canvas[8][7] = '*'; canvas[8][8] = '*'; canvas[8][9] = '*'; canvas[8][10] = '*'; canvas[8][11] = '*'; canvas[8][12] = '*'; canvas[8][13] = '*';
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    
    drawHeart(canvas);
    
    printf("\n\n");
    printf("   ♥   ♥   ♥   ♥   ♥   ♥   \n");
    printf("   ♥                             ♥  \n");
    printf("       My Heart is Yours!        \n");
    printf("   ♥                             ♥  \n");
    printf("   ♥   ♥   ♥   ♥   ♥   ♥   \n");

    printCanvas(canvas);
    
    return 0;
}