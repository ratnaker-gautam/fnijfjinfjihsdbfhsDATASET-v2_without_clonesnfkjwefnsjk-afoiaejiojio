//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 30
#define MAX_NEIGHBORS 8

struct cell {
    int x, y;
    int age;
    char alive;
};

void init_world(struct cell world[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            world[i][j].x = i;
            world[i][j].y = j;
            world[i][j].age = 0;
            world[i][j].alive = rand() % 2;
        }
    }
}

void print_world(struct cell world[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (world[i][j].alive) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(struct cell world[SIZE][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && world[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE].alive) {
                count++;
            }
        }
    }
    return count;
}

void next_generation(struct cell world[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(world, i, j);
            if (world[i][j].alive) {
                if (neighbors < 2) {
                    world[i][j].alive = 0;
                } else if (neighbors > 3) {
                    world[i][j].alive = 0;
                }
            } else {
                if (neighbors == 3) {
                    world[i][j].alive = 1;
                }
            }
            world[i][j].age++;
        }
    }
}

int main() {
    srand(time(NULL));
    struct cell world[SIZE][SIZE];
    init_world(world);

    int generation = 0;
    while (1) {
        print_world(world);
        next_generation(world);
        generation++;
        if (generation == 100) {
            break;
        }
    }

    return 0;
}