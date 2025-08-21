//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define BLOCK_SIZE 2

void draw_world(int world[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (world[y][x] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int world[HEIGHT][WIDTH] = {0};

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            world[y][x] = rand() % 2;
        }
    }

    while (1) {
        system("clear");
        draw_world(world);

        printf("Press any key to continue...\n");
        getchar();

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (world[y][x] == 1) {
                    if (rand() % 2 == 0) {
                        world[y][x] = 0;
                    }
                } else {
                    if (rand() % 2 == 0) {
                        world[y][x] = 1;
                    }
                }
            }
        }
    }

    return 0;
}