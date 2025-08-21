//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 41
#define HEIGHT 41

typedef struct {
    int x, y;
} point;

typedef struct {
    int alive;
    point position;
} cell;

cell grid[WIDTH][HEIGHT];

void print_grid(void) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[j][i].alive)
                printf("#");
            else
                printf(".");
        }
        printf("\n");
    }
}

void update_cell(int x, int y) {
    int alive_neighbors = 0;

    if (x > 0 && grid[x - 1][y].alive) alive_neighbors++;
    if (x < WIDTH - 1 && grid[x + 1][y].alive) alive_neighbors++;
    if (y > 0 && grid[x][y - 1].alive) alive_neighbors++;
    if (y < HEIGHT - 1 && grid[x][y + 1].alive) alive_neighbors++;
    if (x > 0 && y > 0 && grid[x - 1][y - 1].alive) alive_neighbors++;
    if (x > 0 && y < HEIGHT - 1 && grid[x - 1][y + 1].alive) alive_neighbors++;
    if (x < WIDTH - 1 && y > 0 && grid[x + 1][y - 1].alive) alive_neighbors++;
    if (x < WIDTH - 1 && y < HEIGHT - 1 && grid[x + 1][y + 1].alive) alive_neighbors++;

    if (grid[x][y].alive && (alive_neighbors < 2 || alive_neighbors > 3))
        grid[x][y].alive = 0;
    else if (!grid[x][y].alive && alive_neighbors == 3)
        grid[x][y].alive = 1;
}

void shift_grid(void) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            update_cell(j, i);
            grid[j][i].position.x = j;
            grid[j][i].position.y = i;
        }
    }
}

int main() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[j][i].alive = rand() % 2;
            grid[j][i].position.x = j;
            grid[j][i].position.y = i;
        }
    }

    for (;;) {
        shift_grid();
        print_grid();
        usleep(50000);
    }

    return 0;
}