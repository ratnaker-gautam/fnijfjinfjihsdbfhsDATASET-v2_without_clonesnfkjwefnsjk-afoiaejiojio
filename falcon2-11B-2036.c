//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 20
#define WALL_CHAR 'X'
#define PATH_CHAR '.'

void print_grid(char grid[][MAX_ROWS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(char grid[][MAX_ROWS], int rows, int cols) {
    // Initialize grid with wall characters
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            grid[i][j] = WALL_CHAR;
        }
    }

    // Create a starting point
    int start_x = rand() % cols;
    int start_y = rand() % rows;
    grid[start_y][start_x] = PATH_CHAR;

    // Generate maze using Prim's algorithm
    int current_x = start_x;
    int current_y = start_y;
    char current_char = grid[current_y][current_x];

    int neighbors[8];

    // Loop until all cells are visited
    while (1) {
        // Get neighboring cells
        neighbors[0] = current_x - 1;
        neighbors[1] = current_x + 1;
        neighbors[2] = current_y - 1;
        neighbors[3] = current_y + 1;
        neighbors[4] = current_x - 1, current_y - 1;
        neighbors[5] = current_x - 1, current_y + 1;
        neighbors[6] = current_x + 1, current_y - 1;
        neighbors[7] = current_x + 1, current_y + 1;

        // Check if neighbor is not visited and is a wall
        for (int i = 0; i < 8; i++) {
            if (grid[neighbors[i]][current_y]!= current_char && grid[neighbors[i]][current_y] == WALL_CHAR) {
                // Mark neighbor as visited and path
                grid[neighbors[i]][current_y] = PATH_CHAR;
                current_x = neighbors[i];
                current_y = current_y;
                break;
            }
        }

        // Check if all cells are visited
        if (grid[current_y][current_x] == PATH_CHAR) {
            break;
        }
    }

    // Print generated maze
    printf("\nGenerated Maze:\n");
    print_grid(grid, rows, cols);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    // Create grid and print initial state
    char grid[MAX_ROWS][MAX_COLS] = { {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'},
                                    {'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W', 'W'}
                                   };

    printf("Initial State:\n");
    print_grid(grid, MAX_ROWS, MAX_COLS);

    // Generate maze
    generate_maze(grid, MAX_ROWS, MAX_COLS);

    // Print generated maze
    printf("\nGenerated Maze:\n");
    print_grid(grid, MAX_ROWS, MAX_COLS);

    return 0;
}