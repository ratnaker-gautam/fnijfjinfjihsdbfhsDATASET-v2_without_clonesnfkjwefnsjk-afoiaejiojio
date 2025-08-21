//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
// Cyberpunk Game of Life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define ALIVE 1
#define DEAD 0

int world[WIDTH][HEIGHT];
int nextWorld[WIDTH][HEIGHT];

void initializeWorld() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            world[i][j] = rand() % 2;
        }
    }
}

void printWorld() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", world[i][j]);
        }
        printf("\n");
    }
}

void updateWorld() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < WIDTH && j + l >= 0 && j + l < HEIGHT) {
                        neighbors += world[i + k][j + l];
                    }
                }
            }
            if (world[i][j] == ALIVE) {
                if (neighbors < 2) {
                    nextWorld[i][j] = DEAD;
                } else if (neighbors > 3) {
                    nextWorld[i][j] = DEAD;
                } else {
                    nextWorld[i][j] = ALIVE;
                }
            } else {
                if (neighbors == 3) {
                    nextWorld[i][j] = ALIVE;
                } else {
                    nextWorld[i][j] = DEAD;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initializeWorld();
    for (int i = 0; i < 100; i++) {
        printWorld();
        updateWorld();
        memcpy(world, nextWorld, sizeof(world));
        sleep(1);
    }
    return 0;
}