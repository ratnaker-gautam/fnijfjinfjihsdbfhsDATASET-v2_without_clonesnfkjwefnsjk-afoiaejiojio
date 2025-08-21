//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50
#define NEIGHBORS 8

int grid[ROWS][COLS];
int new_grid[ROWS][COLS];

void init_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid(char* message) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", grid[i][j]? '#' : '.');
        }
        printf("\n");
    }
    printf("%s\n", message);
}

void count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + ROWS) % ROWS;
            int ny = (y + j + COLS) % COLS;
            count += grid[nx][ny];
        }
    }
    new_grid[x][y] = count == 3 || (count == 2 && grid[x][y]);
}

void next_generation() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count_neighbors(i, j);
        }
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    print_grid("Initial Grid");

    while (1) {
        next_generation();
        print_grid("Next Generation");
        if (getchar() == 'q') {
            break;
        }
    }

    return 0;
}