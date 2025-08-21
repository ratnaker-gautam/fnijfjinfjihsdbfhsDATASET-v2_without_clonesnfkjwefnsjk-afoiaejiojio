//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define NUM_DROPS 1000
#define DROP_INTERVAL 10
#define PIPE_UP '|'
#define PIPE_DOWN '.'
#define PIPE_LEFT '.'
#define PIPE_RIGHT '.'
#define PIPE_CONNECTED '*'
#define PIPE_CONNECTED_UP '*'
#define PIPE_CONNECTED_DOWN '*'
#define PIPE_CONNECTED_LEFT '*'
#define PIPE_CONNECTED_RIGHT '*'

char grid[HEIGHT][WIDTH];
int num_drops;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = PIPE_DOWN;
        }
    }
}

void draw_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void drop(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }

    if (grid[y][x] == PIPE_DOWN) {
        grid[y][x] = PIPE_CONNECTED;
    } else if (grid[y][x] == PIPE_CONNECTED) {
        grid[y][x] = PIPE_CONNECTED_DOWN;
    }
}

int count_drops() {
    int count = 0;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == PIPE_CONNECTED_DOWN) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    srand(time(NULL));
    init_grid();

    int x, y;
    for (int i = 0; i < NUM_DROPS; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        drop(x, y);
    }

    draw_grid();

    int num_connected = count_drops();
    printf("Number of connected drops: %d\n", num_connected);

    return 0;
}