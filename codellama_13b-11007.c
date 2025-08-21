//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: retro
// A retro-style Game of Life example program in C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define RULE_1 0b11100110
#define RULE_2 0b01101110

int grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void apply_rules(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            if (grid[x + i][y + j] == 1) count++;
        }
    }
    if (count == 3) {
        grid[x][y] = 1;
    } else if (count < 2 || count > 3) {
        grid[x][y] = 0;
    }
}

void next_generation() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            apply_rules(i, j);
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    print_grid();
    for (int i = 0; i < 10; i++) {
        next_generation();
        print_grid();
    }
    return 0;
}