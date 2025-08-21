//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze data structure
typedef struct {
    int x;
    int y;
    bool visited;
} MazeCell;

// Define the maze array
MazeCell maze[MAZE_WIDTH][MAZE_HEIGHT];

// Define the stack data structure
typedef struct {
    int x;
    int y;
} StackNode;

// Define the stack array
StackNode stack[MAZE_WIDTH * MAZE_HEIGHT];

// Initialize the stack
int stackTop = -1;

// Function to push a node onto the stack
void push(int x, int y) {
    stack[++stackTop].x = x;
    stack[stackTop].y = y;
}

// Function to pop a node from the stack
void pop(int *x, int *y) {
    *x = stack[stackTop].x;
    *y = stack[stackTop].y;
    stackTop--;
}

// Function to check if a cell is valid
bool isValidCell(int x, int y) {
    return (x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && !maze[x][y].visited);
}

// Function to find a path through the maze
bool findPath(int startX, int startY, int endX, int endY) {
    // Initialize the starting cell
    maze[startX][startY].visited = true;

    // Push the starting cell onto the stack
    push(startX, startY);

    // While the stack is not empty
    while (stackTop >= 0) {
        // Pop the top cell from the stack
        int x, y;
        pop(&x, &y);

        // Check if the current cell is the end cell
        if (x == endX && y == endY) {
            return true;
        }

        // Check if the cell to the right is valid
        if (isValidCell(x + 1, y)) {
            // Push the cell to the right onto the stack
            push(x + 1, y);
        }

        // Check if the cell to the down is valid
        if (isValidCell(x, y + 1)) {
            // Push the cell to the right onto the stack
            push(x, y + 1);
        }

        // Check if the cell to the left is valid
        if (isValidCell(x - 1, y)) {
            // Push the cell to the right onto the stack
            push(x - 1, y);
        }

        // Check if the cell to the up is valid
        if (isValidCell(x, y - 1)) {
            // Push the cell to the right onto the stack
            push(x, y - 1);
        }
    }

    // No path found
    return false;
}

// Function to print the maze
void printMaze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[j][i].visited ? '#' : '.');
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the maze
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j].visited = false;
        }
    }

    // Find a path through the maze
    if (findPath(0, 0, MAZE_WIDTH - 1, MAZE_HEIGHT - 1)) {
        printf("Path found:\n");
        printMaze();
    } else {
        printf("No path found\n");
    }

    return 0;
}