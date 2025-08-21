//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: creative
// Intricate Maze Visualization in ASCII Art

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants for grid size and cell types
#define GRID_SIZE 50
#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

// Global variables for the grid
char grid[GRID_SIZE][GRID_SIZE];
int start_x, start_y, end_x, end_y;

// Function to initialize the grid with walls
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = WALL;
        }
    }
}

// Function to create a random maze using depth-first search
void generate_maze() {
    srand(time(NULL));  // Initialize random number generator

    // Create a stack and push the starting cell
    int stack[GRID_SIZE * GRID_SIZE][2];
    int top = 0;
    stack[top][0] = start_x;
    stack[top][1] = start_y;

    // While the stack is not empty
    while (top >= 0) {
        // Pop the top cell from the stack
        int x = stack[top][0];
        int y = stack[top][1];
        top--;

        // Mark the cell as part of the path
        grid[x][y] = PATH;

        // Get a list of available neighbors
        int neighbors[4][2] = {{x - 1, y}, {x + 1, y}, {x, y - 1}, {x, y + 1}};

        // Shuffle the neighbors to add randomness
        for (int i = 0; i < 4; i++) {
            int rand_idx = rand() % 4;
            int temp_x = neighbors[i][0];
            int temp_y = neighbors[i][1];
            neighbors[i][0] = neighbors[rand_idx][0];
            neighbors[i][1] = neighbors[rand_idx][1];
            neighbors[rand_idx][0] = temp_x;
            neighbors[rand_idx][1] = temp_y;
        }

        // Try to visit each neighbor
        for (int i = 0; i < 4; i++) {
            int nx = neighbors[i][0];
            int ny = neighbors[i][1];

            // If the neighbor is within the grid and is a wall
            if (nx >= 0 && nx < GRID_SIZE && ny >= 0 && ny < GRID_SIZE && grid[nx][ny] == WALL) {
                // Push the neighbor onto the stack
                top++;
                stack[top][0] = nx;
                stack[top][1] = ny;
            }
        }
    }
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the grid
    init_grid();

    // Choose random starting and ending points
    start_x = rand() % GRID_SIZE;
    start_y = rand() % GRID_SIZE;
    end_x = rand() % GRID_SIZE;
    end_y = rand() % GRID_SIZE;

    // Mark the starting and ending points
    grid[start_x][start_y] = START;
    grid[end_x][end_y] = END;

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}