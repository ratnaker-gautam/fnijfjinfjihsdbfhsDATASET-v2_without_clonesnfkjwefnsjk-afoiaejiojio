//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH  10
#define MAZE_HEIGHT 10

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the maze
    int maze[MAZE_WIDTH][MAZE_HEIGHT];
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            // Set the initial value of each cell to 1 (wall)
            maze[i][j] = 1;
        }
    }

    // Create the start and end points of the maze
    int start_x = rand() % MAZE_WIDTH;
    int start_y = rand() % MAZE_HEIGHT;
    int end_x = rand() % MAZE_WIDTH;
    int end_y = rand() % MAZE_HEIGHT;

    // Create a stack to store the cells that have been visited
    int stack[MAZE_WIDTH * MAZE_HEIGHT];
    int stack_top = 0;

    // Push the start cell onto the stack
    stack[stack_top++] = start_x * MAZE_WIDTH + start_y;

    // While the stack is not empty
    while (stack_top > 0) {
        // Pop the top cell from the stack
        int cell = stack[--stack_top];
        int x = cell / MAZE_WIDTH;
        int y = cell % MAZE_WIDTH;

        // If the cell is not a wall
        if (maze[x][y] != 0) {
            // Set the cell to 0 (open)
            maze[x][y] = 0;

            // If the cell is not the end point
            if (x != end_x || y != end_y) {
                // Push the neighboring cells onto the stack
                if (x > 0 && maze[x - 1][y] == 1) {
                    stack[stack_top++] = (x - 1) * MAZE_WIDTH + y;
                }
                if (x < MAZE_WIDTH - 1 && maze[x + 1][y] == 1) {
                    stack[stack_top++] = (x + 1) * MAZE_WIDTH + y;
                }
                if (y > 0 && maze[x][y - 1] == 1) {
                    stack[stack_top++] = x * MAZE_WIDTH + y - 1;
                }
                if (y < MAZE_HEIGHT - 1 && maze[x][y + 1] == 1) {
                    stack[stack_top++] = x * MAZE_WIDTH + y + 1;
                }
            }
        }
    }

    // Print the maze
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }

    return 0;
}