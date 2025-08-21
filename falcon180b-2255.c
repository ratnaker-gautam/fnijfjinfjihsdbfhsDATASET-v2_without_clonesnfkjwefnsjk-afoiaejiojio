//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int num_occupied;
double porosity;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    num_occupied = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                num_occupied++;
            }
        }
    }
    porosity = (double)num_occupied / (ROWS * COLS);
}

void display_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                if (grid[nx][ny] == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

void percolate(int x, int y) {
    grid[x][y] = 2;
    num_occupied--;
    porosity = (double)num_occupied / (ROWS * COLS);
}

int main() {
    init_grid();
    display_grid();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            num_occupied++;
            porosity = (double)num_occupied / (ROWS * COLS);
        }
    }

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == 0) {
            int neighbors = count_neighbors(x, y);
            if (neighbors == 1) {
                percolate(x, y);
                num_occupied--;
                porosity = (double)num_occupied / (ROWS * COLS);
            }
        }
    }

    display_grid();

    return 0;
}