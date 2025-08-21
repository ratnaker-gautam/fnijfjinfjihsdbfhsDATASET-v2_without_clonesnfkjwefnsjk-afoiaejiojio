//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000

int grid[SIZE][SIZE];
int num_drops;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    for (int i = 0; i < SIZE; i++) {
        grid[i][0] = 1;
        grid[i][SIZE - 1] = 1;
    }
    for (int j = 0; j < SIZE; j++) {
        grid[0][j] = 1;
        grid[SIZE - 1][j] = 1;
    }
}

void drop(int x, int y) {
    if (y >= SIZE) {
        return;
    }
    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_drops++;
    } else {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        while (dx!= 0 || dy!= 0) {
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && grid[nx][ny] == 0) {
                drop(nx, ny);
            } else {
                dx = rand() % 3 - 1;
                dy = rand() % 3 - 1;
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    percolate();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = 0;
        drop(x, y);
    }
    print_grid();
    printf("Total drops: %d\n", num_drops);
    return 0;
}