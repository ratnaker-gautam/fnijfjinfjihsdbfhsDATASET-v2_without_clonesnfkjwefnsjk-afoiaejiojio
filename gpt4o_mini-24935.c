//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void printKingdom(int kingdom[HEIGHT][WIDTH]) {
    printf("\n*~*~*~*~* The Kingdom of Life *~*~*~*~*\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (kingdom[y][x] == 1) {
                printf(" K "); // Knight
            } else {
                printf(" . "); // Empty land
            }
        }
        printf("\n");
    }
    printf("*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*\n");
}

int countNeighbors(int kingdom[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (!(i == 0 && j == 0)) {
                int newX = (x + i + WIDTH) % WIDTH;
                int newY = (y + j + HEIGHT) % HEIGHT;
                count += kingdom[newY][newX];
            }
        }
    }
    return count;
}

void updateKingdom(int kingdom[HEIGHT][WIDTH]) {
    int newKingdom[HEIGHT][WIDTH] = {0}; // A new kingdom to evolve into

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(kingdom, x, y);
            if (kingdom[y][x] == 1) {
                // A knight survives if it has 2 or 3 knights around
                newKingdom[y][x] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                // A knight is born in an empty land if exactly 3 knights surround
                newKingdom[y][x] = (neighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy the new kingdom to the current kingdom
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            kingdom[y][x] = newKingdom[y][x];
        }
    }
}

int main() {
    int kingdom[HEIGHT][WIDTH] = {0}; // The kingdom starts empty

    // Initialize the kingdom with some knights (randomly placed)
    for (int i = 0; i < 50; i++) { // Spawn 50 knights at random locations
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        kingdom[y][x] = 1;
    }

    while (1) {
        printKingdom(kingdom);
        updateKingdom(kingdom);
        usleep(300000); // Pause for a moment to view changes
    }

    return 0;
}