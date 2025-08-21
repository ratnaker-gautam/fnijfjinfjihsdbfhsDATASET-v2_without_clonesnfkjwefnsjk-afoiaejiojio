//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Cell states
#define ALIVE 1
#define DEAD 0

// Directions
#define LEFT -1
#define RIGHT 1
#define UP -1
#define DOWN 1

int main() {
    int width = 20;
    int height = 20;
    bool alive[height][width];
    int count = 0;

    while (true) {
        // Initialize the grid
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                alive[i][j] = false;
            }
        }

        // Simulate one iteration of the game
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                int liveNeighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        int x = j + k;
                        int y = i + l;
                        if (x >= 0 && x < width && y >= 0 && y < height && alive[y][x]) {
                            liveNeighbors++;
                        }
                    }
                }
                if (alive[i][j]) {
                    if (liveNeighbors < 2 || liveNeighbors > 3) {
                        alive[i][j] = false;
                    }
                } else {
                    if (liveNeighbors == 3) {
                        alive[i][j] = true;
                    }
                }
            }
        }

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (alive[i][j]) {
                    count++;
                }
            }
        }

        printf("Iteration %d: %d alive cells\n", count, count);
    }

    return 0;
}