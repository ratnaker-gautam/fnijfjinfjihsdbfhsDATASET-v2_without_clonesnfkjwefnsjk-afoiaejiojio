//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

// Cell structure
typedef struct {
    int x;
    int y;
    int age;
    int alive;
} Cell;

// Create a new cell
Cell new_cell(int x, int y) {
    Cell cell = {x, y, 0, 1};
    return cell;
}

// Print the grid
void print_grid(Cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].alive) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Count the number of alive neighbors
int count_neighbors(Cell grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(y + i + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH].alive) {
                count++;
            }
        }
    }
    return count;
}

// Update the grid
void update_grid(Cell grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, j, i);
            if (grid[i][j].alive && (neighbors < 2 || neighbors > 3)) {
                grid[i][j].alive = 0;
            } else if (!grid[i][j].alive && neighbors == 3) {
                grid[i][j].alive = 1;
            }
            grid[i][j].age++;
        }
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the grid with random cells
    Cell grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_cell(j, i);
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid(grid);

    // Run the game for 5 generations
    for (int generation = 0; generation < 5; generation++) {
        // Print the current generation
        printf("\nGeneration %d:\n", generation + 1);
        print_grid(grid);

        // Update the grid
        update_grid(grid);
    }

    return 0;
}