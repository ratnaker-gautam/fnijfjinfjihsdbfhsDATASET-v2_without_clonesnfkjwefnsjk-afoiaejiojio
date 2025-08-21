//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int x;
    int y;
    int age;
} cell_t;

cell_t cells[WIDTH * HEIGHT];

void init_cells(void) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            cells[i * HEIGHT + j].x = i * 10;
            cells[i * HEIGHT + j].y = j * 10;
            cells[i * HEIGHT + j].age = 0;
        }
    }
}

void update_cells(void) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (cells[i * HEIGHT + j].age == 0) {
                cells[i * HEIGHT + j].age = 1;
            } else if (cells[i * HEIGHT + j].age == 1) {
                cells[i * HEIGHT + j].age = 2;
            } else if (cells[i * HEIGHT + j].age == 2) {
                cells[i * HEIGHT + j].age = 3;
            }
            cells[i * HEIGHT + j].x += (cells[i * HEIGHT + j].age / 2) * 10;
            cells[i * HEIGHT + j].y += (cells[i * HEIGHT + j].age / 2) * 10;
        }
    }
}

void draw_cells(void) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("{%d, %d} ", cells[i * HEIGHT + j].x, cells[i * HEIGHT + j].y);
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    init_cells();
    for (int i = 0; i < 1000; i++) {
        update_cells();
        draw_cells();
    }
    return 0;
}