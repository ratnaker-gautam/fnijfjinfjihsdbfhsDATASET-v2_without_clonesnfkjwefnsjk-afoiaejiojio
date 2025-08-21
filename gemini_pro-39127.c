//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: accurate
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the dimensions of the maze
#define WIDTH 20
#define HEIGHT 20

// Define the four possible directions
#define NORTH 1
#define EAST 2
#define SOUTH 3
#define WEST 4

// Create a 2D array to represent the maze
int maze[WIDTH][HEIGHT];

// Function to generate a random number between 1 and 4
int rand_int(int n) {
    return rand() % n + 1;
}

// Function to generate a new maze
void generate_maze() {
    // Initialize the maze with all walls
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = 1;
        }
    }

    // Create a stack to keep track of the cells that have been visited
    int stack[WIDTH * HEIGHT];
    int top = 0;

    // Push the starting cell onto the stack
    stack[top++] = 0;

    // While the stack is not empty
    while (top > 0) {
        // Pop the top cell off the stack
        int cell = stack[--top];

        // Get the coordinates of the cell
        int x = cell % WIDTH;
        int y = cell / WIDTH;

        // Mark the cell as visited
        maze[x][y] = 0;

        // Get a list of the unvisited neighbors of the cell
        int neighbors[4];
        int num_neighbors = 0;
        if (x > 0 && maze[x - 1][y] == 1) {
            neighbors[num_neighbors++] = NORTH;
        }
        if (y > 0 && maze[x][y - 1] == 1) {
            neighbors[num_neighbors++] = EAST;
        }
        if (x < WIDTH - 1 && maze[x + 1][y] == 1) {
            neighbors[num_neighbors++] = SOUTH;
        }
        if (y < HEIGHT - 1 && maze[x][y + 1] == 1) {
            neighbors[num_neighbors++] = WEST;
        }

        // If the cell has any unvisited neighbors
        if (num_neighbors > 0) {
            // Choose a random unvisited neighbor
            int neighbor = neighbors[rand_int(num_neighbors) - 1];

            // Push the neighbor onto the stack
            stack[top++] = cell + neighbor;

            // Remove the wall between the cell and the neighbor
            switch (neighbor) {
                case NORTH:
                    maze[x][y - 1] = 0;
                    break;
                case EAST:
                    maze[x + 1][y] = 0;
                    break;
                case SOUTH:
                    maze[x][y + 1] = 0;
                    break;
                case WEST:
                    maze[x - 1][y] = 0;
                    break;
            }
        }
    }
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a new maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}