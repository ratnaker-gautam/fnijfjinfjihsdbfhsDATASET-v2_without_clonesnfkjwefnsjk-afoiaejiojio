//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define ROWS (HEIGHT + 2)
#define COLS (WIDTH + 2)
#define DROPS 1000
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int count = 0;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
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

int check_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    if (x < COLS - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (y < ROWS - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate_row(int row) {
    for (int col = 0; col < COLS; col++) {
        if (grid[row][col] == 1) {
            grid[row][col] = 0;
            count--;
        }
    }
}

void add_drop(int x, int y) {
    if (y >= HEIGHT - 1) {
        percolate_row(y);
    } else {
        grid[y + 1][x] = 1;
        count++;
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (grid[y][x] == 0 && rand() % 100 < THRESHOLD * 100) {
            add_drop(x, y);
        }
    }

    print_grid();

    return 0;
}