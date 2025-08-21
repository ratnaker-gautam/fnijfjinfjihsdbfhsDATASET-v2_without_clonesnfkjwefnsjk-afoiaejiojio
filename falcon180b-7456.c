//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int num_drops;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    num_drops = 0;
}

void add_drop() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    if (grid[y][x] == 0) {
        grid[y][x] = 1;
        num_drops++;
    }
}

void update_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = 0;
            if (i > 0 && grid[i-1][j] == 1) count++;
            if (i < HEIGHT - 1 && grid[i+1][j] == 1) count++;
            if (j > 0 && grid[i][j-1] == 1) count++;
            if (j < WIDTH - 1 && grid[i][j+1] == 1) count++;
            if (count == 3 && grid[i][j] == 0) {
                grid[i][j] = 1;
                num_drops++;
            } else if (count!= 3 && grid[i][j] == 1) {
                grid[i][j] = 0;
                num_drops--;
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 0) {
                printf(". ");
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

int main() {
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        add_drop();
    }
    while (num_drops > 0) {
        update_grid();
        print_grid();
    }
    printf("Simulation complete. %d drops were added.\n", DROPS);
    return 0;
}