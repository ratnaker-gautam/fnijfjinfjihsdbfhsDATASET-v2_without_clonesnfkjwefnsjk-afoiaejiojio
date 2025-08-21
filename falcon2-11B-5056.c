//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 40
#define COLS 40
#define SIZE ROWS * COLS

typedef struct {
    int alive;
    int neighbors;
} Cell;

Cell cells[SIZE];
int generations = 0;

void initialize_cells() {
    int i;
    for (i = 0; i < SIZE; i++) {
        cells[i].alive = 0;
        cells[i].neighbors = 0;
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", cells[i * COLS + j].alive);
        }
        printf("\n");
    }
}

void run_game() {
    int i, j, k;
    int next_gen[SIZE];

    for (i = 0; i < SIZE; i++) {
        next_gen[i] = 0;
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int n = count_neighbors(i, j);

            if (cells[i * COLS + j].alive && (n == 2 || n == 3)) {
                next_gen[i * COLS + j] = 1;
            } else if (!cells[i * COLS + j].alive && n == 3) {
                next_gen[i * COLS + j] = 1;
            } else {
                next_gen[i * COLS + j] = cells[i * COLS + j].alive;
            }
        }
    }

    for (i = 0; i < SIZE; i++) {
        cells[i].alive = next_gen[i];
    }

    generations++;
}

int count_neighbors(int i, int j) {
    int count = 0;

    if (i > 0 && j > 0 && i < ROWS - 1 && j < COLS - 1) {
        if (cells[(i - 1) * COLS + j - 1].alive) {
            count++;
        }

        if (cells[(i - 1) * COLS + j].alive) {
            count++;
        }

        if (cells[(i - 1) * COLS + j + 1].alive) {
            count++;
        }

        if (cells[(i + 1) * COLS + j - 1].alive) {
            count++;
        }

        if (cells[(i + 1) * COLS + j].alive) {
            count++;
        }

        if (cells[(i + 1) * COLS + j + 1].alive) {
            count++;
        }

        if (cells[(i - 1) * COLS + j + COLS - 1].alive) {
            count++;
        }

        if (cells[(i + 1) * COLS + j + COLS - 1].alive) {
            count++;
        }
    }

    return count;
}

int main() {
    initialize_cells();

    while (true) {
        run_game();

        print_board();

        if (generations % 100 == 0) {
            printf("Generation %d\n", generations);
        }

        printf("\nPress any key to continue...");
        getchar();
    }

    return 0;
}