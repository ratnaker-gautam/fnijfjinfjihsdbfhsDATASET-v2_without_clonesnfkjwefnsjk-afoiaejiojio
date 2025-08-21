//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define DROP_RATE 0.5
#define DROP_SIZE 3

typedef struct {
    int x;
    int y;
} Point;

void init_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = '.';
        }
    }
}

int is_valid_move(int x, int y, char grid[ROWS][COLS]) {
    if (x >= 0 && x < ROWS && y >= 0 && y < COLS && grid[x][y] == '.') {
        return 1;
    }
    return 0;
}

void move_drop(int x, int y, char grid[ROWS][COLS]) {
    if (y + DROP_SIZE >= COLS) {
        grid[x][COLS - 1] = '*';
    } else {
        grid[x][y + DROP_SIZE] = '*';
    }
}

int main() {
    srand(time(NULL));

    char grid[ROWS][COLS];
    init_grid(grid);

    int drops = 0;

    while (drops < 100) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (is_valid_move(x, y, grid)) {
            grid[x][y] = '*';
            drops++;
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}