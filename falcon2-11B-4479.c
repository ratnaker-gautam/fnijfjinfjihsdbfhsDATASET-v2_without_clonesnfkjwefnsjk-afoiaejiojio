//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>
#define MAX_ROW 20
#define MAX_COL 20
#define ROWS (MAX_ROW + 2)
#define COLS (MAX_COL + 2)
#define NEIGHBOURS 8

typedef struct {
    int live_neighbours;
    int live_count;
} Cell;

typedef struct {
    Cell cells[ROWS][COLS];
} Grid;

void initialize_grid(Grid* grid) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid->cells[i][j].live_neighbours = 0;
            grid->cells[i][j].live_count = 0;
        }
    }
}

void print_grid(const Grid* grid) {
    for (int i = 1; i < ROWS - 1; i++) {
        for (int j = 1; j < COLS - 1; j++) {
            printf("%c", (grid->cells[i][j].live_count == 0)? '.' : 'O');
        }
        printf("\n");
    }
    printf("   ");
    for (int i = 1; i < COLS - 1; i++) {
        printf("%c", (i == COLS - 1)? '\n' : '|');
    }
    printf("   ");
    for (int i = 1; i < ROWS - 1; i++) {
        printf("%c", (i == ROWS - 1)? '\n' : '-');
    }
}

void update_grid(Grid* grid) {
    for (int i = 1; i < ROWS - 1; i++) {
        for (int j = 1; j < COLS - 1; j++) {
            int live_neighbours = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    int new_row = i + k;
                    int new_col = j + l;
                    if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS) {
                        if (grid->cells[new_row][new_col].live_count == 1) {
                            live_neighbours++;
                        }
                    }
                }
            }
            if (grid->cells[i][j].live_count == 3 && live_neighbours == 2) {
                grid->cells[i][j].live_count++;
            } else if (grid->cells[i][j].live_count == 2 && live_neighbours == 3) {
                grid->cells[i][j].live_count++;
            } else if (grid->cells[i][j].live_count == 1 && live_neighbours == 3) {
                grid->cells[i][j].live_count++;
            } else if (grid->cells[i][j].live_count == 0 && live_neighbours == 3) {
                grid->cells[i][j].live_count++;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initialize_grid(&grid);
    while (true) {
        print_grid(&grid);
        update_grid(&grid);
        usleep(100000);
    }
    return 0;
}