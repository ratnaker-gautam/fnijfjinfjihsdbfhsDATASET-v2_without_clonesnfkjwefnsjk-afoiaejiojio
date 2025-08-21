//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define NUM_CELLS (WIDTH * HEIGHT)
#define NUM_NEIGHBORS 9

typedef struct {
    int x, y;
} Cell;

Cell cells[NUM_CELLS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CELLS; i++) {
        cells[i].x = rand() % WIDTH;
        cells[i].y = rand() % HEIGHT;
    }
}

void draw() {
    for (int i = 0; i < NUM_CELLS; i++) {
        if (cells[i].x % 2 == 0 && cells[i].y % 2 == 0) {
            printf("#");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void neighbor_count(int x, int y, int* count) {
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            if (nx >= 0 && ny >= 0 && nx < WIDTH && ny < HEIGHT) {
                (*count)++;
            }
        }
    }
}

void next_generation() {
    for (int i = 0; i < NUM_CELLS; i++) {
        int count = 0;
        neighbor_count(cells[i].x, cells[i].y, &count);
        if (count == 2 || count == 3) {
            cells[i].x = (cells[i].x + 1) % WIDTH;
            cells[i].y = (cells[i].y + 1) % HEIGHT;
        } else if (count < 2) {
            cells[i].x = -1;
            cells[i].y = -1;
        } else {
            cells[i].x = -1;
            cells[i].y = -1;
        }
    }
}

int main() {
    init();
    for (int i = 0; i < 10; i++) {
        draw();
        next_generation();
        usleep(100000);
    }
    return 0;
}