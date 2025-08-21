//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int alive;
    int x;
    int y;
} Cell;

int main() {
    Cell *grid = malloc(100 * sizeof(Cell));
    if (!grid) {
        fprintf(stderr, "Failed to allocate memory for grid\n");
        return 1;
    }
    for (int i = 0; i < 100; i++) {
        grid[i].alive = 0;
        grid[i].x = rand() % 100;
        grid[i].y = rand() % 100;
    }

    int num_iterations = 1000;
    for (int i = 0; i < num_iterations; i++) {
        int num_neighbors = 0;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if (j == 0 && k == 0)
                    continue;
                int neighbor_x = grid[i].x + j;
                int neighbor_y = grid[i].y + k;
                if (neighbor_x >= 0 && neighbor_x < 100 && neighbor_y >= 0 && neighbor_y < 100 && grid[neighbor_y].alive == 1)
                    num_neighbors++;
            }
        }
        if (grid[i].alive == 1 && num_neighbors < 2) {
            grid[i].alive = 0;
        } else if (grid[i].alive == 0 && num_neighbors == 3) {
            grid[i].alive = 1;
        }
    }

    for (int i = 0; i < 100; i++) {
        if (grid[i].alive == 1)
            printf("X");
        else
            printf(" ");
    }
    printf("\n");
    free(grid);
    return 0;
}