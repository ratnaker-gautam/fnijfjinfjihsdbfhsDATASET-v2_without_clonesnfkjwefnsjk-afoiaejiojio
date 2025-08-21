//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 60
#define CANVAS_SIZE (WIDTH * HEIGHT)
#define CELL_SIZE 4
#define FPS 30
#define DELAY (1000 / FPS)

typedef struct {
    int x, y;
} Point;

typedef struct {
    int alive;
    Point pos;
} Cell;

Cell canvas[WIDTH][HEIGHT];

void init_canvas() {
    int i, j, rand_seed;

    srand(time(NULL));

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            canvas[i][j].alive = rand() % 2;
            canvas[i][j].pos.x = i;
            canvas[i][j].pos.y = j;
        }
    }

    rand_seed = rand();
    srand(rand_seed);
}

bool check_neighbours(int x, int y) {
    int i, j, count = 0;

    for (i = x - 1; i <= x + 1; i++) {
        for (j = y - 1; j <= y + 1; j++) {
            if ((i >= 0 && i < WIDTH && j >= 0 && j < HEIGHT) && canvas[i][j].alive != canvas[x][y].alive) {
                count++;
            }
        }
    }

    return count == 3 || (count == 2 && canvas[x][y].alive);
}

void update_canvas() {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            canvas[i][j].alive = check_neighbours(i, j);
        }
    }
}

void print_canvas() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf(canvas[j][i].alive ? "#" : ".");
        }
        printf("\n");
    }
}

void animate() {
    update_canvas();
    system("clear");
    print_canvas();
    usleep(DELAY);
}

int main() {
    init_canvas();

    while (true) {
        animate();
    }

    return 0;
}