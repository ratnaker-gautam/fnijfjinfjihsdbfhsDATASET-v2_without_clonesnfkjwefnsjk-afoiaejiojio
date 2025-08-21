//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

// Define the grid of aliens
int alienGrid[MAX_WIDTH][MAX_HEIGHT] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

// Define the movement direction of the aliens
int alienDirection = 1;

// Function to draw the aliens
void drawAliens() {
    for (int x = 0; x < MAX_WIDTH; x++) {
        for (int y = 0; y < MAX_HEIGHT; y++) {
            if (alienGrid[x][y] == 1) {
                printf("A ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to move the aliens
void moveAliens() {
    switch (alienDirection) {
        case 1:
            for (int x = 0; x < MAX_WIDTH; x++) {
                alienGrid[x][0] = 1;
            }
            alienDirection = -1;
            break;
        case -1:
            for (int x = MAX_WIDTH - 1; x >= 0; x--) {
                alienGrid[x][0] = 1;
            }
            alienDirection = 1;
            break;
    }
}

// Main game loop
int main() {
    // Draw the aliens
    drawAliens();

    // Move the aliens
    moveAliens();

    // Draw the aliens again
    drawAliens();

    return 0;
}