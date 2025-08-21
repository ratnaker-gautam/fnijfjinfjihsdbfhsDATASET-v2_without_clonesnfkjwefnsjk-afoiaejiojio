//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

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

void draw_cells() {
    for (int i = 0; i < MAX_CELLS; i++) {
        if (cells[i].state == 1) {
            printf("O ");
        } else {
            printf(". ");
        }
    }
    printf("\n");
}

void update_cells() {
    for (int i = 0; i < MAX_CELLS; i++) {
        int num_alive_neighbors = 0;
        for (int x = -1; x <= 1; x++) {
            for (int y = -1; y <= 1; y++) {
                if (cells[i].x + x >= 0 && cells[i].x + x < MAX_CELLS && cells[i].y + y >= 0 && cells[i].y + y < MAX_CELLS && cells[i].state == 1) {
                    num_alive_neighbors++;
                }
            }
        }
        if (num_alive_neighbors < 2) {
            cells[i].state = 0;
        } else if (num_alive_neighbors == 2) {
            cells[i].state = 1;
        }
    }
}

int main() {
    initialize_cells();
    cells[0].x = 0;
    cells[0].y = 0;
    cells[0].state = 1;
    cells[1].x = 1;
    cells[1].y = 0;
    cells[1].state = 1;
    cells[2].x = 2;
    cells[2].y = 0;
    cells[2].state = 1;

    for (int i = 0; i < 10; i++) {
        draw_cells();
        update_cells();
    }

    return 0;
}