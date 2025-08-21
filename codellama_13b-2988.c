//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

typedef struct {
    int x;
    int y;
} Cell;

void print_maze(int maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int generate_maze(int maze[WIDTH][HEIGHT]) {
    // Initialize the maze
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = 0;
        }
    }

    // Start with a single cell
    int cell_x = rand() % WIDTH;
    int cell_y = rand() % HEIGHT;
    maze[cell_x][cell_y] = 1;

    // Iterate until the maze is fully generated
    while (1) {
        // Generate a random direction
        int direction = rand() % 4;

        // Get the adjacent cell coordinates
        int adjacent_x = cell_x + (direction == 0 ? -1 : direction == 1 ? 1 : 0);
        int adjacent_y = cell_y + (direction == 2 ? -1 : direction == 3 ? 1 : 0);

        // Check if the adjacent cell is valid
        if (adjacent_x >= 0 && adjacent_x < WIDTH && adjacent_y >= 0 && adjacent_y < HEIGHT) {
            // Check if the adjacent cell is already visited
            if (maze[adjacent_x][adjacent_y] == 0) {
                // Mark the adjacent cell as visited
                maze[adjacent_x][adjacent_y] = 1;

                // Update the current cell coordinates
                cell_x = adjacent_x;
                cell_y = adjacent_y;
            }
        }

        // Check if the maze is fully generated
        if (cell_x == 0 && cell_y == 0) {
            break;
        }
    }

    return 0;
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Declare a 2D array to represent the maze
    int maze[WIDTH][HEIGHT];

    // Generate the maze
    generate_maze(maze);

    // Print the maze
    print_maze(maze);

    return 0;
}