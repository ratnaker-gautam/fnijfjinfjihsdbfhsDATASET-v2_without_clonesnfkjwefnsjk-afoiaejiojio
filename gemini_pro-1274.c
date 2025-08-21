//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 24
#define ALIVE 'X'
#define DEAD '.'

typedef struct {
    char grid[WIDTH][HEIGHT];
    int alive;
} World;

World world;

void init_world() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            world.grid[i][j] = DEAD;
        }
    }
    world.alive = 0;
}

void print_world() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", world.grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
                continue;
            }
            if (world.grid[nx][ny] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void update_world() {
    World new_world;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = count_neighbors(i, j);
            if (world.grid[i][j] == ALIVE) {
                if (neighbors == 2 || neighbors == 3) {
                    new_world.grid[i][j] = ALIVE;
                } else {
                    new_world.grid[i][j] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    new_world.grid[i][j] = ALIVE;
                } else {
                    new_world.grid[i][j] = DEAD;
                }
            }
        }
    }
    world = new_world;
}

int main() {
    init_world();
    while (1) {
        print_world();
        update_world();
        usleep(100000);
    }
    return 0;
}