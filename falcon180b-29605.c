//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50
#define NUM_STATES 3

enum state {
    DEAD,
    ALIVE,
    BORN
};

typedef struct {
    int row;
    int col;
    enum state state;
} cell_t;

cell_t grid[MAX_ROWS][MAX_COLS];

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j].row = i;
            grid[i][j].col = j;
            grid[i][j].state = DEAD;
        }
    }
}

void print_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j].state == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[row + i][col + j].state == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void update_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j].state == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    grid[i][j].state = DEAD;
                }
            } else if (grid[i][j].state == DEAD) {
                if (neighbors == 3) {
                    grid[i][j].state = BORN;
                }
            }
        }
    }
}

int main() {
    init_grid();
    int iterations = 0;
    while (iterations < 100) {
        print_grid();
        update_grid();
        iterations++;
        usleep(100000);
    }
    return 0;
}