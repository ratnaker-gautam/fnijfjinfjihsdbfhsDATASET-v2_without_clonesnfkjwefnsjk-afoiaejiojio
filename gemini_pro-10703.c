//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Maze data
int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Maze solver data
typedef struct {
    int x;
    int y;
    int direction;
} Solver;

// Maze solver directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Maze solver stack
#define STACK_SIZE 100
Solver stack[STACK_SIZE];
int stack_top = -1;

// Function to push a solver onto the stack
void push(Solver solver) {
    if (stack_top == STACK_SIZE - 1) {
        printf("Error: Stack overflow\n");
        exit(1);
    }

    stack[++stack_top] = solver;
}

// Function to pop a solver from the stack
Solver pop() {
    if (stack_top == -1) {
        printf("Error: Stack underflow\n");
        exit(1);
    }

    return stack[stack_top--];
}

// Function to find a path through the maze
int find_path(Solver start, Solver end) {
    // Initialize the solver
    Solver solver = start;

    // Push the start solver onto the stack
    push(solver);

    // While the stack is not empty
    while (stack_top != -1) {
        // Pop the top solver from the stack
        solver = pop();

        // Check if the solver is at the end of the maze
        if (solver.x == end.x && solver.y == end.y) {
            return 1;
        }

        // Try to move the solver in each direction
        for (int i = 0; i < 4; i++) {
            // Get the next direction
            int direction = (solver.direction + i) % 4;

            // Get the next coordinates
            int x = solver.x;
            int y = solver.y;

            switch (direction) {
                case NORTH:
                    y--;
                    break;
                case EAST:
                    x++;
                    break;
                case SOUTH:
                    y++;
                    break;
                case WEST:
                    x--;
                    break;
            }

            // Check if the next coordinates are valid
            if (x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] == 0) {
                // Push the next solver onto the stack
                Solver next_solver = {x, y, direction};
                push(next_solver);
            }
        }
    }

    // No path found
    return 0;
}

// Main function
int main() {
    // Initialize the start and end solvers
    Solver start = {0, 0, NORTH};
    Solver end = {9, 9, NORTH};

    // Find a path through the maze
    int found = find_path(start, end);

    // Print the result
    if (found) {
        printf("Path found!\n");
    } else {
        printf("No path found\n");
    }

    return 0;
}