//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Types of cells
#define FLOOR '.'
#define WALL '#'

// Directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// A cell in the maze
typedef struct cell {
    char type;
    int visited;
    int north;
    int east;
    int south;
    int west;
} cell;

// The maze
cell maze[HEIGHT][WIDTH];

// The stack of cells to visit
int stack[WIDTH * HEIGHT];
int stack_top = 0;

// Initialize the maze
void init_maze() {
    // Set all cells to walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j].type = WALL;
            maze[i][j].visited = 0;
            maze[i][j].north = 1;
            maze[i][j].east = 1;
            maze[i][j].south = 1;
            maze[i][j].west = 1;
        }
    }
}

// Push a cell onto the stack
void push_stack(int x, int y) {
    stack[stack_top++] = x * WIDTH + y;
}

// Pop a cell from the stack
int pop_stack() {
    return stack[--stack_top];
}

// Check if a cell is valid
int valid_cell(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && !maze[y][x].visited;
}

// Carve a passage in a given direction
void carve_passage(int x, int y, int direction) {
    switch (direction) {
        case NORTH:
            maze[y][x].north = 0;
            maze[y - 1][x].south = 0;
            break;
        case EAST:
            maze[y][x].east = 0;
            maze[y][x + 1].west = 0;
            break;
        case SOUTH:
            maze[y][x].south = 0;
            maze[y + 1][x].north = 0;
            break;
        case WEST:
            maze[y][x].west = 0;
            maze[y][x - 1].east = 0;
            break;
    }
}

// Generate the maze
void generate_maze() {
    // Initialize the maze
    init_maze();

    // Set the starting cell
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    maze[y][x].type = FLOOR;
    maze[y][x].visited = 1;

    // Push the starting cell onto the stack
    push_stack(x, y);

    // While the stack is not empty
    while (stack_top > 0) {
        // Pop a cell from the stack
        int cell = pop_stack();
        x = cell % WIDTH;
        y = cell / WIDTH;

        // Get a random direction
        int direction = rand() % 4;

        // If the cell has a valid neighbor in the chosen direction
        if (valid_cell(x + (direction == EAST ? 1 : 0) - (direction == WEST ? 1 : 0), y + (direction == SOUTH ? 1 : 0) - (direction == NORTH ? 1 : 0))) {
            // Carve a passage in the chosen direction
            carve_passage(x, y, direction);

            // Mark the neighbor as visited
            maze[y + (direction == SOUTH ? 1 : 0) - (direction == NORTH ? 1 : 0)][x + (direction == EAST ? 1 : 0) - (direction == WEST ? 1 : 0)].visited = 1;

            // Push the neighbor onto the stack
            push_stack(x + (direction == EAST ? 1 : 0) - (direction == WEST ? 1 : 0), y + (direction == SOUTH ? 1 : 0) - (direction == NORTH ? 1 : 0));
        }
    }
}

// Print the maze
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j].type);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}