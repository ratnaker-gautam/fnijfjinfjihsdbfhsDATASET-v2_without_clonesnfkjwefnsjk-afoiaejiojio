//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the maze
#define WIDTH 10
#define HEIGHT 10

// Define the possible directions
enum direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// Define the structure of a cell
typedef struct cell {
    int x;
    int y;
    int walls;
} cell;

// Create the maze
cell maze[WIDTH][HEIGHT];

// Initialize the maze
void init_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            maze[i][j].walls = 15;
        }
    }
}

// Print the maze
void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Print the top wall
            if (maze[i][j].walls & (1 << NORTH)) {
                printf("+---");
            } else {
                printf("+   ");
            }
        }
        printf("+\n");

        // Print the left wall
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j].walls & (1 << WEST)) {
                printf("|   ");
            } else {
                printf("    ");
            }
        }
        printf("|\n");
    }

    // Print the bottom wall
    for (int i = 0; i < WIDTH; i++) {
        printf("+---");
    }
    printf("+\n");
}

// Generate the maze
void generate_maze() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a stack to store the cells that have been visited
    int stack[WIDTH * HEIGHT];
    int top = 0;

    // Start at a random cell
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    // Push the starting cell onto the stack
    stack[top++] = maze[x][y].x | (maze[x][y].y << 4);

    // While the stack is not empty
    while (top > 0) {
        // Pop the top cell from the stack
        int cell = stack[--top];
        x = cell & 0xf;
        y = cell >> 4;

        // Mark the cell as visited
        maze[x][y].walls = 0;

        // Get a list of the unvisited neighbors of the cell
        int neighbors[4];
        int num_neighbors = 0;
        if (x > 0 && maze[x - 1][y].walls != 0) {
            neighbors[num_neighbors++] = NORTH;
        }
        if (y > 0 && maze[x][y - 1].walls != 0) {
            neighbors[num_neighbors++] = WEST;
        }
        if (x < WIDTH - 1 && maze[x + 1][y].walls != 0) {
            neighbors[num_neighbors++] = SOUTH;
        }
        if (y < HEIGHT - 1 && maze[x][y + 1].walls != 0) {
            neighbors[num_neighbors++] = EAST;
        }

        // If there are any unvisited neighbors
        if (num_neighbors > 0) {
            // Choose a random neighbor
            int neighbor = neighbors[rand() % num_neighbors];

            // Remove the wall between the cell and the neighbor
            switch (neighbor) {
                case NORTH:
                    maze[x][y].walls &= ~(1 << NORTH);
                    maze[x - 1][y].walls &= ~(1 << SOUTH);
                    break;
                case WEST:
                    maze[x][y].walls &= ~(1 << WEST);
                    maze[x][y - 1].walls &= ~(1 << EAST);
                    break;
                case SOUTH:
                    maze[x][y].walls &= ~(1 << SOUTH);
                    maze[x + 1][y].walls &= ~(1 << NORTH);
                    break;
                case EAST:
                    maze[x][y].walls &= ~(1 << EAST);
                    maze[x][y + 1].walls &= ~(1 << WEST);
                    break;
            }

            // Push the neighbor onto the stack
            stack[top++] = maze[x + (neighbor == EAST) - (neighbor == WEST)][y + (neighbor == SOUTH) - (neighbor == NORTH)].x | (maze[x + (neighbor == EAST) - (neighbor == WEST)][y + (neighbor == SOUTH) - (neighbor == NORTH)].y << 4);
        }
    }
}

// Main function
int main() {
    // Initialize the maze
    init_maze();

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}