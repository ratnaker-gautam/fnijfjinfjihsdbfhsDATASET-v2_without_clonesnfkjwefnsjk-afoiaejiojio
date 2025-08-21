//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#define WIDTH 80
#define HEIGHT 25

typedef struct {
    bool born, survive;
    unsigned int min, max;
} rule;

void init(bool *grid, int size) {
    for (int i = 0; i < size; i++)
        grid[i] = rand() % 2;
}

void display(bool *grid) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++)
            printf("%c", grid[y * WIDTH + x] ? '#' : ' ');
        printf("\n");
    }
}

bool evolve(bool *grid, rule r) {
    bool *next = malloc(WIDTH * HEIGHT * sizeof(bool));
    memcpy(next, grid, WIDTH * HEIGHT * sizeof(bool));

    bool changed = false;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int n = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (dy == 0 && dx == 0)
                        continue;
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT)
                        continue;
                    n += grid[ny * WIDTH + nx];
                }
            }

            bool alive = grid[y * WIDTH + x];
            bool next_alive = false;
            if (alive)
                next_alive = r.survive && n >= r.min && n <= r.max;
            else
                next_alive = r.born && n >= r.min && n <= r.max;

            if (alive != next_alive) {
                changed = true;
                next[y * WIDTH + x] = next_alive;
            }
        }
    }

    memcpy(grid, next, WIDTH * HEIGHT * sizeof(bool));
    free(next);

    return changed;
}

int main() {
    srand(time(NULL));

    bool grid[WIDTH * HEIGHT];
    init(grid, WIDTH * HEIGHT);

    rule r[2] = {
        {false, false, 3, 3},
        {true, true, 2, 3},
    };

    int gen = 0;
    while (1) {
        printf("\033[2J\033[1;1H");
        printf("Generation %d\n", gen++);
        display(grid);
        if (!evolve(grid, r[0]) && !evolve(grid, r[1]))
            break;
        getchar();
    }

    return 0;
}