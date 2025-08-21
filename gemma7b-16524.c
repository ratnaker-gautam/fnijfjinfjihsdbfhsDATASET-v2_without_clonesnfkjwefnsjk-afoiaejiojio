//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_CELLS 10

typedef struct Cell {
    int x;
    int y;
    int state;
} Cell;

Cell cells[MAX_CELLS];

void initialize_cells() {
    for (int i = 0; i < MAX_CELLS; i++) {
        cells[i].x = -1;
        cells[i].y = -1;
        cells[i].state = 0;
    }
}

void simulate_game_of_life() {
    initialize_cells();
    srand(time(NULL));

    for (int i = 0; i < MAX_CELLS; i++) {
        cells[i].x = rand() % MAX_CELLS;
        cells[i].y = rand() % MAX_CELLS;
        cells[i].state = rand() % 2;
    }

    for (int t = 0; t < 10; t++) {
        for (int i = 0; i < MAX_CELLS; i++) {
            int neighbors = 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (cells[i].x + dx >= 0 && cells[i].x + dx < MAX_CELLS && cells[i].y + dy >= 0 && cells[i].y + dy < MAX_CELLS) {
                        if (cells[i].state == 1 && cells[i].state == cells[i].state) {
                            neighbors++;
                        }
                    }
                }
            }

            if (cells[i].state == 0 && neighbors == 3) {
                cells[i].state = 1;
            } else if (cells[i].state == 1 && (neighbors < 2 || neighbors > 3)) {
                cells[i].state = 0;
            }
        }
    }

    for (int i = 0; i < MAX_CELLS; i++) {
        printf("(%d, %d) state: %d\n", cells[i].x, cells[i].y, cells[i].state);
    }
}

int main() {
    simulate_game_of_life();
    return 0;
}