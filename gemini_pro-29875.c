//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10

// The maze array
int maze[MAZE_SIZE][MAZE_SIZE] = {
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

// The visited array
int visited[MAZE_SIZE][MAZE_SIZE];

// The stack array
int stack[MAZE_SIZE * MAZE_SIZE];
int stack_top = 0;

// The directions array
int directions[4][2] = {
    {-1, 0}, // Up
    {0, 1},  // Right
    {1, 0},  // Down
    {0, -1}  // Left
};

// Push a cell onto the stack
void push(int x, int y) {
    stack[stack_top++] = x;
    stack[stack_top++] = y;
}

// Pop a cell from the stack
void pop(int *x, int *y) {
    *x = stack[--stack_top];
    *y = stack[--stack_top];
}

// Is the cell valid?
int is_valid(int x, int y) {
    return x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && !visited[x][y] && !maze[x][y];
}

// Find a path through the maze using depth-first search
int find_path(int x, int y) {
    // Mark the cell as visited
    visited[x][y] = 1;

    // Push the cell onto the stack
    push(x, y);

    // If the cell is the exit, return true
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
        return 1;
    }

    // Try all four directions
    for (int i = 0; i < 4; i++) {
        int next_x = x + directions[i][0];
        int next_y = y + directions[i][1];

        // If the cell is valid, visit it
        if (is_valid(next_x, next_y)) {
            if (find_path(next_x, next_y)) {
                return 1;
            }
        }
    }

    // No path found, backtrack
    pop(&x, &y);
    visited[x][y] = 0;

    return 0;
}

// Print the maze
void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Find a path through the maze
    int path_found = find_path(0, 0);

    // Print the maze
    print_maze();

    // Print the path
    if (path_found) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}