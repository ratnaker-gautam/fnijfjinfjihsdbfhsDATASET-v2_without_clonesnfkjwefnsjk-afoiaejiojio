//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

void drawFace(char face[HEIGHT][WIDTH]) {
    // Initialize the face with spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            face[i][j] = ' ';
        }
    }

    // Define the shocked face using ASCII characters
    // Head
    face[1][7] = '*'; face[1][8] = '*'; face[1][9] = '*'; face[1][10] = '*';
    face[2][6] = '*'; face[2][11] = '*';
    face[3][5] = '*'; face[3][12] = '*';
    face[4][4] = '*'; face[4][13] = '*';
    face[5][3] = '*'; face[5][14] = '*';
    face[6][2] = '*'; face[6][15] = '*';
    face[7][1] = '*'; face[7][16] = '*';
    face[8][0] = '*'; face[8][17] = '*';
    
    // Eyes
    face[4][8] = 'O'; // Left Eye
    face[4][10] = 'O'; // Right Eye
    
    // Mouth (Shocked expression)
    face[6][8] = 'U';
    face[6][9] = ' ';
    face[6][10] = ' ';

    // Add details to the mouth randomly
    int randMouthStart = rand() % 4 + 7;
    int randMouthEnd = randMouthStart + (rand() % 3);
    for (int j = randMouthStart; j <= randMouthEnd && j < WIDTH; j++) {
        face[6][j] = '-';
    }
}

void printFace(char face[HEIGHT][WIDTH]) {
    // Print the constructed face
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(face[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    char face[HEIGHT][WIDTH];
    drawFace(face);
    printf("Here's a shocked face pixel art!\n");
    printFace(face);

    return 0;
}