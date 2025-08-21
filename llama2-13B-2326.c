//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CELLS 100
#define CELL_SIZE 10

typedef struct {
    int alive;
    int next;
} cell_t;

cell_t cells[MAX_CELLS];

void init_cells(void) {
    int i;

    for (i = 0; i < MAX_CELLS; i++) {
        cells[i].alive = (rand() % 2) == 0;
        cells[i].next = i + 1;
    }
}

void update_cells(void) {
    int i, j;

    for (i = 0; i < MAX_CELLS; i++) {
        if (cells[i].alive) {
            if (cells[i].next >= MAX_CELLS) {
                cells[i].next = 0;
            }
            cells[i].next++;
        }
        for (j = i + 1; j < MAX_CELLS; j++) {
            if (cells[j].alive && cells[i].next == cells[j].next) {
                cells[i].next++;
            }
        }
    }
}

void draw_cells(void) {
    int i;

    for (i = 0; i < MAX_CELLS; i++) {
        if (cells[i].alive) {
            printf("O ");
        } else {
            printf("_ ");
        }
    }
    printf("\n");
}

int main(void) {
    init_cells();

    while (1) {
        update_cells();
        draw_cells();
        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}