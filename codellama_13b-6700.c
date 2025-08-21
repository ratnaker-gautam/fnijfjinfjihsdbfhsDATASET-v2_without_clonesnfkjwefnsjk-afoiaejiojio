//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: standalone
// Game of Life example program
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define NUM_ITERATIONS 100

// Grid data structure
typedef struct {
    int x;
    int y;
} GridCell;

// Initialize the grid with random values
void init_grid(GridCell *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i * GRID_SIZE + j].x = rand() % 2;
            grid[i * GRID_SIZE + j].y = rand() % 2;
        }
    }
}

// Print the grid
void print_grid(GridCell *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i * GRID_SIZE + j].x);
        }
        printf("\n");
    }
}

// Apply the Game of Life rules
void apply_rules(GridCell *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int count = 0;
            for (int k = -1; k < 2; k++) {
                for (int l = -1; l < 2; l++) {
                    int x = i + k;
                    int y = j + l;
                    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) continue;
                    count += grid[x * GRID_SIZE + y].x;
                }
            }
            if (grid[i * GRID_SIZE + j].x == 1) {
                if (count < 2 || count > 3) grid[i * GRID_SIZE + j].x = 0;
            } else {
                if (count == 3) grid[i * GRID_SIZE + j].x = 1;
            }
        }
    }
}

// Main program
int main() {
    srand(time(NULL));
    GridCell grid[GRID_SIZE * GRID_SIZE];
    init_grid(grid);
    print_grid(grid);
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        apply_rules(grid);
        print_grid(grid);
    }
    return 0;
}