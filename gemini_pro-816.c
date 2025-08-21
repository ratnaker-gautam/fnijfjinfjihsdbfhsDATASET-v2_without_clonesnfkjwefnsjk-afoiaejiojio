//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: mathematical
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAZE_WIDTH 25
#define MAZE_HEIGHT 21

int maze[MAZE_HEIGHT][MAZE_WIDTH];

void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze() {
    // Initialize the maze with walls
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            maze[i][j] = '#';
        }
    }

    // Create a stack to store the cells that have been visited
    int stack[MAZE_WIDTH * MAZE_HEIGHT];
    int stack_size = 0;

    // Push the starting cell onto the stack
    stack[stack_size++] = 0;

    // While the stack is not empty
    while (stack_size > 0) {
        // Pop the top cell from the stack
        int cell = stack[--stack_size];

        // Get the coordinates of the cell
        int x = cell % MAZE_WIDTH;
        int y = cell / MAZE_WIDTH;

        // If the cell has not been visited
        if (maze[y][x] == '#') {
            // Mark the cell as visited
            maze[y][x] = ' ';

            // Push the neighboring cells onto the stack
            if (x > 0) stack[stack_size++] = cell - 1;
            if (y > 0) stack[stack_size++] = cell - MAZE_WIDTH;
            if (x < MAZE_WIDTH - 1) stack[stack_size++] = cell + 1;
            if (y < MAZE_HEIGHT - 1) stack[stack_size++] = cell + MAZE_WIDTH;
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}