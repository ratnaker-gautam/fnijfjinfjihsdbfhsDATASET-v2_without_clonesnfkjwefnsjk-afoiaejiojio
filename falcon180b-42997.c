//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define NUM_CELLS (WIDTH * HEIGHT)

enum {
    DEAD = 0,
    ALIVE = 1
};

void init_cells(int cells[NUM_CELLS]) {
    int i;
    for (i = 0; i < NUM_CELLS; i++) {
        cells[i] = DEAD;
    }
}

void print_cells(int cells[NUM_CELLS]) {
    int i;
    for (i = 0; i < NUM_CELLS; i++) {
        if (cells[i] == ALIVE) {
            printf("#");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void game_of_life(int cells[NUM_CELLS]) {
    int new_cells[NUM_CELLS];
    int i, j, count;

    for (i = 0; i < NUM_CELLS; i++) {
        count = 0;
        if (i > 0 && cells[i - 1] == ALIVE) {
            count++;
        }
        if (i < WIDTH - 1 && cells[i + 1] == ALIVE) {
            count++;
        }
        if (j > 0 && cells[i] == ALIVE) {
            count++;
        }
        if (j < HEIGHT - 1 && cells[i + WIDTH] == ALIVE) {
            count++;
        }

        if (cells[i] == ALIVE) {
            if (count < 2) {
                new_cells[i] = DEAD;
            } else if (count > 3) {
                new_cells[i] = DEAD;
            } else {
                new_cells[i] = ALIVE;
            }
        } else {
            if (count == 3) {
                new_cells[i] = ALIVE;
            } else {
                new_cells[i] = DEAD;
            }
        }
    }

    for (i = 0; i < NUM_CELLS; i++) {
        cells[i] = new_cells[i];
    }
}

int main() {
    int cells[NUM_CELLS];
    int i;

    srand(time(NULL));

    init_cells(cells);

    for (i = 0; i < 10; i++) {
        game_of_life(cells);
        print_cells(cells);
    }

    return 0;
}