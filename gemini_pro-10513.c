//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: invasive
#include <stdlib.h>
#include <stdio.h>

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
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Current position
int x = 1, y = 1;

// Stack of visited positions
int stack[MAZE_WIDTH * MAZE_HEIGHT];
int stack_top = 0;

// Function to check if a position is valid
int is_valid(int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && maze[y][x] == 0;
}

// Function to push a position onto the stack
void push(int x, int y) {
    stack[stack_top++] = x;
    stack[stack_top++] = y;
}

// Function to pop a position from the stack
void pop(int *x, int *y) {
    *x = stack[--stack_top];
    *y = stack[--stack_top];
}

// Function to find a path through the maze
int find_path() {
    // While the stack is not empty
    while (stack_top > 0) {
        // Pop the current position from the stack
        pop(&x, &y);

        // If the current position is the exit
        if (x == MAZE_WIDTH - 2 && y == MAZE_HEIGHT - 2) {
            return 1;
        }

        // Check if the position to the right is valid
        if (is_valid(x + 1, y)) {
            // Push the position to the right onto the stack
            push(x + 1, y);
        }

        // Check if the position to the bottom is valid
        if (is_valid(x, y + 1)) {
            // Push the position to the bottom onto the stack
            push(x, y + 1);
        }

        // Check if the position to the left is valid
        if (is_valid(x - 1, y)) {
            // Push the position to the left onto the stack
            push(x - 1, y);
        }

        // Check if the position to the top is valid
        if (is_valid(x, y - 1)) {
            // Push the position to the top onto the stack
            push(x, y - 1);
        }
    }

    // If the stack is empty, no path was found
    return 0;
}

int main() {
    // Find a path through the maze
    int found = find_path();

    // Print the result
    if (found) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}