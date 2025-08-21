//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROP_RATE 0.5
#define NUM_DROPS 1000

int grid[SIZE][SIZE];
int num_drops;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    grid[x][y] = 1;
}

int count_drops() {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < NUM_DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (rand() % 100 < DROP_RATE * 100) {
            add_drop(x, y);
            num_drops++;
        }
    }
    printf("Total drops: %d\n", num_drops);
    printf("Drops remaining: %d\n", SIZE * SIZE - num_drops);
    return 0;
}