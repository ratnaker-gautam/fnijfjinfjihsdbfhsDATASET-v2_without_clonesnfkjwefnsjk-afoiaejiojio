//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 25
#define ALIVE '*'
#define DEAD ' '

typedef struct {
    char grid[HEIGHT][WIDTH];
    bool alive[HEIGHT][WIDTH];
} World;

void init_world(World *world) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            world->grid[y][x] = DEAD;
            world->alive[y][x] = false;
        }
    }
}

void print_world(World *world) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", world->grid[y][x]);
        }
        printf("\n");
    }
}

void update_world(World *world) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    if (dy == 0 && dx == 0) {
                        continue;
                    }
                    int ny = (y + dy + HEIGHT) % HEIGHT;
                    int nx = (x + dx + WIDTH) % WIDTH;
                    neighbors += world->alive[ny][nx];
                }
            }

            if (world->alive[y][x]) {
                if (neighbors < 2 || neighbors > 3) {
                    world->grid[y][x] = DEAD;
                    world->alive[y][x] = false;
                }
            } else {
                if (neighbors == 3) {
                    world->grid[y][x] = ALIVE;
                    world->alive[y][x] = true;
                }
            }
        }
    }
}

int main() {
    World world;
    init_world(&world);

    // Place some initial cells in the world
    world.grid[10][10] = ALIVE;
    world.alive[10][10] = true;

    world.grid[11][11] = ALIVE;
    world.alive[11][11] = true;

    world.grid[12][12] = ALIVE;
    world.alive[12][12] = true;

    // Run the simulation
    for (int i = 0; i < 100; i++) {
        print_world(&world);
        printf("\n");
        update_world(&world);
    }

    return 0;
}