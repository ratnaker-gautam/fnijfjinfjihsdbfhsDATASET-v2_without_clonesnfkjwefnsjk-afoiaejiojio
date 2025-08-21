//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CELLS 100
#define MAX_GENERATIONS 10

typedef struct cell {
    int alive;
    int neighbors_alive;
} cell_t;

cell_t cells[MAX_CELLS];
int generation;

void init_cells(void) {
    int i;
    for (i = 0; i < MAX_CELLS; i++) {
        cells[i].alive = rand() % 2;
        cells[i].neighbors_alive = 0;
    }
}

void update_cells(void) {
    int i, j;
    for (i = 0; i < MAX_CELLS; i++) {
        for (j = 0; j < MAX_CELLS; j++) {
            if (i != j) {
                cells[i].neighbors_alive += cells[j].alive;
            }
        }
        cells[i].alive = cells[i].alive * cells[i].neighbors_alive / (MAX_CELLS * 2);
        cells[i].neighbors_alive = 0;
    }
}

void draw_cells(void) {
    int i;
    for (i = 0; i < MAX_CELLS; i++) {
        printf("%d ", cells[i].alive);
    }
    printf("\n");
}

int main(void) {
    srand(time(NULL));
    init_cells();
    for (generation = 0; generation < MAX_GENERATIONS; generation++) {
        update_cells();
        draw_cells();
        printf("Generation %d\n", generation);
    }
    return 0;
}