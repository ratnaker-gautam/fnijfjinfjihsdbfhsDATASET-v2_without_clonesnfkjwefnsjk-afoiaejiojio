//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 100

int grid[SIZE][SIZE];
int num_drops;
int drops;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, nx, ny;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (grid[x][y] == 1) {
            nx = x;
            ny = y - 1;
            while (ny >= 0 && grid[nx][ny] == 1) {
                grid[nx][ny] = 0;
                ny--;
            }
        } else {
            nx = x;
            ny = y + 1;
            while (ny < SIZE && grid[nx][ny] == 1) {
                grid[nx][ny] = 0;
                ny++;
            }
        }
    }
}

int main() {
    init();
    print_grid();
    percolate();
    print_grid();
    return 0;
}