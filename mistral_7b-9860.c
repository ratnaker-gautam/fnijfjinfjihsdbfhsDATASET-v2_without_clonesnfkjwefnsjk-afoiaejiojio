//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

#define N 1024
#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} cell;

cell grid[N];

void init() {
    int i;
    for (i = 0; i < N; i++) {
        grid[i].x = -1;
        grid[i].y = -1;
    }
}

cell random_cell() {
    int i;
    cell c;
    do {
        i = rand() % N;
    } while (grid[i].x != -1);
    grid[i].x = 0;
    grid[i].y = rand() % 3;
    return grid[i];
}

void print_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i * WIDTH + j].x == -1) {
                putchar('.');
            } else {
                putchar('O');
            }
        }
        putchar('\n');
    }
}

void update(cell c) {
    int live_neighbors = 0;
    int i, j;

    for (i = max(0, c.y - 1); i <= min(HEIGHT, c.y + 1); i++) {
        for (j = max(0, c.x - 1); j <= min(WIDTH, c.x + 1); j++) {
            if (i == c.y && j == c.x) continue;
            if (grid[i * WIDTH + j].x == -1) continue;
            if (manhattan_distance(c, grid[i * WIDTH + j]) == 1) live_neighbors++;
        }
    }

    if (live_neighbors < 2 || live_neighbors > 3) {
        grid[c.y * WIDTH + c.x].x = -1;
    }
}

void simulate() {
    cell new_cell;
    int i;

    while (1) {
        print_grid();
        usleep(50000);

        new_cell = random_cell();
        update(new_cell);

        for (i = 0; i < N; i++) {
            if (grid[i].x != -1) update(grid[i]);
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    simulate();
    return 0;
}

int manhattan_distance(cell a, cell b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int max(int a, int b) {
    return a > b ? a : b;
}

int min(int a, int b) {
    return a < b ? a : b;
}