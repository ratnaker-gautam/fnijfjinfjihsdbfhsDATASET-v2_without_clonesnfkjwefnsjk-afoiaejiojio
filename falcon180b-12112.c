//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000
#define MAX_ITERATIONS 1000
#define MAX_DROPS 1000

int drop(int x, int y, int grid[MAX_SIZE][MAX_SIZE], int size) {
    if (x < 0 || x >= size || y < 0 || y >= size) {
        return 0;
    }
    if (grid[y][x] == 0) {
        grid[y][x] = 1;
        return 1;
    }
    return 0;
}

int check_neighbors(int x, int y, int grid[MAX_SIZE][MAX_SIZE], int size) {
    int count = 0;
    if (drop(x - 1, y, grid, size)) {
        count++;
    }
    if (drop(x + 1, y, grid, size)) {
        count++;
    }
    if (drop(x, y - 1, grid, size)) {
        count++;
    }
    if (drop(x, y + 1, grid, size)) {
        count++;
    }
    return count;
}

int percolate(int x, int y, int grid[MAX_SIZE][MAX_SIZE], int size) {
    if (grid[y][x] == 1) {
        grid[y][x] = 0;
        return 1;
    }
    int count = check_neighbors(x, y, grid, size);
    if (count == 1) {
        grid[y][x] = 1;
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    int size = rand() % MAX_SIZE + 1;
    int grid[MAX_SIZE][MAX_SIZE] = { 0 };
    int drops = 0;

    while (drops < MAX_DROPS) {
        int x = rand() % size;
        int y = rand() % size;
        if (drop(x, y, grid, size)) {
            drops++;
        }
    }

    int iterations = 0;
    while (iterations < MAX_ITERATIONS) {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                percolate(i, j, grid, size);
            }
        }
        iterations++;
    }

    int count = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }

    printf("Size: %d\n", size);
    printf("Drops: %d\n", drops);
    printf("Iterations: %d\n", iterations);
    printf("Percolating Drops: %d\n", count);

    return 0;
}