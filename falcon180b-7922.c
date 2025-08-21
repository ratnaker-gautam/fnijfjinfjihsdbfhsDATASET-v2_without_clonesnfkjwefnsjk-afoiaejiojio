//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // size of the grid
#define ALIVE 1 // represents a live cell
#define DEAD 0 // represents a dead cell
#define NEIGHBORS 8 // number of neighboring cells

int grid[SIZE][SIZE]; // the game board

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2; // randomly initialize each cell
        }
    }
}

void printGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void update() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(i, j);
            if (grid[i][j] == ALIVE && (neighbors < 2 || neighbors > 3)) {
                grid[i][j] = DEAD;
            } else if (grid[i][j] == DEAD && neighbors == 3) {
                grid[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    init();
    while (1) {
        printGrid();
        update();
        printf("\n");
        usleep(100000); // sleep for 100ms
    }
    return 0;
}