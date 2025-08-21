//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Maze dimensions
#define WIDTH 21
#define HEIGHT 21

// Maze cells
#define CELL_EMPTY 0
#define CELL_WALL 1
#define CELL_VISITED 2

// Directions
#define DIR_NORTH 0
#define DIR_EAST 1
#define DIR_SOUTH 2
#define DIR_WEST 3

// Stack structure
typedef struct {
    int x;
    int y;
} StackEntry;

// Stack implementation
#define STACK_SIZE 100
StackEntry stack[STACK_SIZE];
int stack_top = -1;

// Maze generation function
void generate_maze() {
    // Initialize the maze
    int maze[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = CELL_WALL;
        }
    }

    // Create a stack
    stack_top = 0;
    stack[stack_top].x = 1;
    stack[stack_top].y = 1;

    // While the stack is not empty
    while (stack_top >= 0) {
        // Pop the top of the stack
        StackEntry current = stack[stack_top--];

        // Mark the current cell as visited
        maze[current.y][current.x] = CELL_EMPTY;

        // Get a list of valid directions
        int directions[4];
        int num_directions = 0;
        if (current.y > 1 && maze[current.y - 1][current.x] == CELL_WALL) {
            directions[num_directions++] = DIR_NORTH;
        }
        if (current.x < WIDTH - 2 && maze[current.y][current.x + 1] == CELL_WALL) {
            directions[num_directions++] = DIR_EAST;
        }
        if (current.y < HEIGHT - 2 && maze[current.y + 1][current.x] == CELL_WALL) {
            directions[num_directions++] = DIR_SOUTH;
        }
        if (current.x > 1 && maze[current.y][current.x - 1] == CELL_WALL) {
            directions[num_directions++] = DIR_WEST;
        }

        // If there are no valid directions, continue
        if (num_directions == 0) {
            continue;
        }

        // Choose a random direction
        int direction = directions[rand() % num_directions];

        // Push the next cell onto the stack
        switch (direction) {
            case DIR_NORTH:
                stack[++stack_top].x = current.x;
                stack[stack_top].y = current.y - 1;
                break;
            case DIR_EAST:
                stack[++stack_top].x = current.x + 1;
                stack[stack_top].y = current.y;
                break;
            case DIR_SOUTH:
                stack[++stack_top].x = current.x;
                stack[stack_top].y = current.y + 1;
                break;
            case DIR_WEST:
                stack[++stack_top].x = current.x - 1;
                stack[stack_top].y = current.y;
                break;
        }
    }

    // Print the maze
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == CELL_WALL) {
                printf("#");
            } else {
                printf(".");
            }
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

    return 0;
}