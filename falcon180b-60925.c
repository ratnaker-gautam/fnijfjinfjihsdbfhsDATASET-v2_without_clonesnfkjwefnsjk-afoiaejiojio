//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 200
#define THRESHOLD 3
#define SLEEP_TIME 50

int grid[HEIGHT][WIDTH];

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_water() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    if (grid[y][x] == 0) {
        grid[y][x] = 1;
    }
}

int count_water() {
    int count = 0;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }

    return count;
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < DROPS; i++) {
        add_water();
        print_grid();
        usleep(SLEEP_TIME * 1000);
    }

    int water_count = count_water();

    if (water_count >= THRESHOLD) {
        printf("The ground is saturated with water.\n");
    } else {
        printf("The ground is not saturated with water.\n");
    }

    return 0;
}