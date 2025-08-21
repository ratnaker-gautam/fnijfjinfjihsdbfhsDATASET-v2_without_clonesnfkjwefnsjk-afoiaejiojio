//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define POPULATION 500
#define GENERATIONS 50
#define NEIGHBOURS 8

int grid[HEIGHT][WIDTH];
int next_grid[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbours(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(y+i)%HEIGHT][(x+j)%WIDTH]) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbours = count_neighbours(j, i);
            if (grid[i][j]) {
                if (neighbours < 2) {
                    next_grid[i][j] = 0;
                } else if (neighbours > 3) {
                    next_grid[i][j] = 0;
                } else {
                    next_grid[i][j] = 1;
                }
            } else {
                if (neighbours == 3) {
                    next_grid[i][j] = 1;
                } else {
                    next_grid[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    init();
    for (int i = 0; i < GENERATIONS; i++) {
        print_grid();
        next_generation();
        for (int j = 0; j < WIDTH; j++) {
            for (int k = 0; k < HEIGHT; k++) {
                grid[k][j] = next_grid[k][j];
            }
        }
    }
    return 0;
}