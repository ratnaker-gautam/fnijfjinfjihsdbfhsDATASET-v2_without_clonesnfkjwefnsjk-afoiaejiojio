//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct {
    int state; // 0 = dead, 1 = alive
    int neighbors; // number of alive neighbors
} cell_t;

cell_t cells[GRID_SIZE][GRID_SIZE]; // 2D array of cells

void init_cells(void); // initialize cells with random states
void apply_rules(void); // apply Game of Life rules to cells
void print_grid(void); // print the current state of the grid

int main(void) {
    srand(time(NULL)); // seed random number generator

    init_cells();

    for (int i = 0; i < 100; i++) {
        apply_rules();
        print_grid();
    }

    return 0;
}

void init_cells(void) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            cells[i][j].state = rand() % 2; // initialize cells with random states
            cells[i][j].neighbors = 0; // reset number of alive neighbors
        }
    }
}

void apply_rules(void) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int neighbors = count_neighbors(i, j); // count number of alive neighbors
            cells[i][j].neighbors = neighbors; // update number of alive neighbors

            if (cells[i][j].state == 1 && neighbors < 2) { // if alive and isolated, die
                cells[i][j].state = 0;
            } else if (cells[i][j].state == 0 && neighbors == 3) { // if dead and surrounded by 3 alive, come to life
                cells[i][j].state = 1;
            } else if (cells[i][j].state == 1 && neighbors >= 4) { // if alive and surrounded by too many, die
                cells[i][j].state = 0;
            }
        }
    }
}

int count_neighbors(int i, int j) {
    int neighbors = 0;

    if (i - 1 >= 0 && cells[i - 1][j].state == 1) {
        neighbors++;
    }
    if (i + 1 < GRID_SIZE && cells[i + 1][j].state == 1) {
        neighbors++;
    }
    if (j - 1 >= 0 && cells[i][j - 1].state == 1) {
        neighbors++;
    }
    if (j + 1 < GRID_SIZE && cells[i][j + 1].state == 1) {
        neighbors++;
    }

    return neighbors;
}

void print_grid(void) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", cells[i][j].state);
        }
        printf("\n");
    }
    printf("\n");
}