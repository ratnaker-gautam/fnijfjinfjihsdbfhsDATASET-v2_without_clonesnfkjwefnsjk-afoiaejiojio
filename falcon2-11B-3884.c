//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Define grid size
    int grid_size = 10;
    
    // Initialize grid with 0s
    int grid[grid_size][grid_size];
    for (int i = 0; i < grid_size; i++) {
        for (int j = 0; j < grid_size; j++) {
            grid[i][j] = 0;
        }
    }
    
    // Define boundary conditions
    int left_boundary = 0;
    int right_boundary = grid_size - 1;
    int top_boundary = 0;
    int bottom_boundary = grid_size - 1;
    
    // Set all boundary cells to 1
    for (int i = left_boundary; i <= right_boundary; i++) {
        for (int j = top_boundary; j <= bottom_boundary; j++) {
            grid[i][j] = 1;
        }
    }
    
    // Initialize open cells
    int open_cells = grid_size * grid_size;
    int open_cell_count = 0;
    
    // Randomly choose a cell and open it
    srand(time(0));
    int random_x = rand() % grid_size;
    int random_y = rand() % grid_size;
    grid[random_x][random_y] = 1;
    open_cells--;
    open_cell_count++;
    
    // Perform percolation simulation
    while (open_cells > 0 && open_cell_count > 0) {
        // Check neighboring cells
        int num_open_neighbors = 0;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) continue; // Skip diagonal neighbors
                int neighbor_x = random_x + i;
                int neighbor_y = random_y + j;
                if (neighbor_x < 0 || neighbor_x >= grid_size || neighbor_y < 0 || neighbor_y >= grid_size) continue;
                if (grid[neighbor_x][neighbor_y] == 1) num_open_neighbors++;
            }
        }
        
        // Check if cell is open
        if (grid[random_x][random_y] == 1) {
            // Check if all neighbors are open
            if (num_open_neighbors == 0) {
                // Close cell
                grid[random_x][random_y] = 0;
                open_cells--;
                open_cell_count--;
            } else {
                // Open cell
                grid[random_x][random_y] = 1;
                open_cells++;
                open_cell_count++;
            }
        } else {
            // Cell is closed
            if (num_open_neighbors > 0) {
                // Open cell
                grid[random_x][random_y] = 1;
                open_cells++;
                open_cell_count++;
            }
        }
    }
    
    // Print results
    printf("Open cells: %d\n", open_cells);
    for (int i = 0; i < grid_size; i++) {
        for (int j = 0; j < grid_size; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}