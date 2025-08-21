//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define TRUE 1
#define FALSE 0

// define the grid
int grid[SIZE][SIZE];

// initialize the grid with random values
void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// print the grid
void print() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// count the number of live neighbors
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            count += grid[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE];
        }
    }
    return count;
}

// update the grid
void update() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == TRUE && (neighbors < 2 || neighbors > 3)) {
                grid[i][j] = FALSE;
            } else if (grid[i][j] == FALSE && neighbors == 3) {
                grid[i][j] = TRUE;
            }
        }
    }
}

// main function
int main() {
    init();
    int generation = 0;
    while (TRUE) {
        printf("Generation %d:\n", generation);
        print();
        update();
        generation++;
        if (generation == 100) {
            break;
        }
    }
    return 0;
}