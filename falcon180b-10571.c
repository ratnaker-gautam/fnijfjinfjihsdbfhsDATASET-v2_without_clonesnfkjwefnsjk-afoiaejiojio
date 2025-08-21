//Falcon-180B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_MINES 20

typedef struct {
    int row;
    int col;
    int is_mine;
} Cell;

void init_game(Cell grid[MAX_ROWS][MAX_COLS]) {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < MAX_ROWS; ++i) {
        for (j = 0; j < MAX_COLS; ++j) {
            grid[i][j].row = i;
            grid[i][j].col = j;
            grid[i][j].is_mine = 0;
        }
    }

    int num_mines = rand() % MAX_MINES + 1;
    int count = 0;

    while (count < num_mines) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;

        if (!grid[row][col].is_mine) {
            grid[row][col].is_mine = 1;
            ++count;
        }
    }
}

void print_game(Cell grid[MAX_ROWS][MAX_COLS]) {
    int i, j;

    for (i = 0; i < MAX_ROWS; ++i) {
        for (j = 0; j < MAX_COLS; ++j) {
            if (grid[i][j].is_mine) {
                printf("* ");
            } else {
                printf("%d ", grid[i][j].row * MAX_COLS + grid[i][j].col + 1);
            }
        }
        printf("\n");
    }
}

int main() {
    Cell grid[MAX_ROWS][MAX_COLS];

    init_game(grid);
    print_game(grid);

    return 0;
}