//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define P 0.5
#define N 6

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void init_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void percolate(char grid[HEIGHT][WIDTH]) {
    int count = 0;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        printf("No percolation.\n");
    } else {
        printf("Percolation with %d occupied sites.\n", count);
    }
}

int main() {
    srand(time(NULL));
    char grid[HEIGHT][WIDTH];
    init_grid(grid);
    for (int i = 0; i < N; i++) {
        int x = rand_int(0, WIDTH - 1);
        int y = rand_int(0, HEIGHT - 1);
        if (grid[y][x] == 0 && rand() % 100 < P * 100) {
            grid[y][x] = 1;
        }
    }
    print_grid(grid);
    percolate(grid);
    return 0;
}