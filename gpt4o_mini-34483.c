//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 20

void initialize_grid(bool grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = false;
        }
    }
}

void print_grid(bool grid[HEIGHT][WIDTH]) {
    system("clear"); // Use "cls" on Windows
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j]) {
                printf("■ ");
            } else {
                printf("· ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int count_neighbors(bool grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH && grid[nx][ny]) {
                count++;
            }
        }
    }
    return count;
}

void update_grid(bool grid[HEIGHT][WIDTH]) {
    bool new_grid[HEIGHT][WIDTH];
    initialize_grid(new_grid);
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j]) {
                // Any live cell with fewer than two live neighbors dies
                // Any live cell with two or three live neighbors lives
                // Any live cell with more than three live neighbors dies
                new_grid[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell
                new_grid[i][j] = (neighbors == 3);
            }
        }
    }
    
    // Copy new_grid to grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

void get_initial_configuration(bool grid[HEIGHT][WIDTH]) {
    printf("Enter the initial configuration. Use '1' for live cells and '0' for dead cells.\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int cell;
            printf("Cell [%d][%d]: ", i, j);
            scanf("%d", &cell);
            grid[i][j] = (cell == 1);
        }
    }
}

int main() {
    bool grid[HEIGHT][WIDTH];
    initialize_grid(grid);
    get_initial_configuration(grid);

    char cont = 'y';

    while (cont == 'y' || cont == 'Y') {
        print_grid(grid);
        update_grid(grid);
        usleep(500000); // Sleep for 0.5 seconds for smoother updates.
        printf("Continue to next generation? (y/n): ");
        scanf(" %c", &cont);
    }

    printf("Game Over.\n");
    return 0;
}