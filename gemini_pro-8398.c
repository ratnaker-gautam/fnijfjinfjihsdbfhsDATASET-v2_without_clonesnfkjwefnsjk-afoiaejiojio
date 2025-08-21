//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: future-proof
// Procedurally generated maze
// Author: Your Name

#include <stdlib.h>
#include <stdio.h>

// Cell states
typedef enum {
    UNVISITED,
    VISITED,
    WALL,
    ENTRY,
    EXIT
} CellState;

// Maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Maze data structure
char maze[MAZE_WIDTH][MAZE_HEIGHT];

// Stack for DFS
int stack[MAZE_WIDTH * MAZE_HEIGHT];
int stack_top = 0;

// Directions
int dx[] = { 0, 1, 0, -1 };
int dy[] = { -1, 0, 1, 0 };

// Generate a maze using DFS
void generate_maze() {
    // Mark all cells as unvisited
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j] = UNVISITED;
        }
    }

    // Set the entry and exit points
    maze[0][0] = ENTRY;
    maze[MAZE_WIDTH - 1][MAZE_HEIGHT - 1] = EXIT;

    // Initialize the stack
    stack[0] = 0;
    stack_top = 1;

    // While the stack is not empty
    while (stack_top > 0) {
        // Pop a cell from the stack
        int cell = stack[--stack_top];
        int x = cell % MAZE_WIDTH;
        int y = cell / MAZE_WIDTH;

        // Mark the cell as visited
        maze[x][y] = VISITED;

        // Shuffle the directions array
        for (int i = 0; i < 4; i++) {
            int r = rand() % 4;
            int tmp = dx[i];
            dx[i] = dx[r];
            dx[r] = tmp;
            tmp = dy[i];
            dy[i] = dy[r];
            dy[r] = tmp;
        }

        // For each direction
        for (int i = 0; i < 4; i++) {
            // Get the neighbor cell
            int nx = x + dx[i];
            int ny = y + dy[i];

            // If the neighbor cell is unvisited
            if (nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT && maze[nx][ny] == UNVISITED) {
                // Carve a passage between the two cells
                maze[x][y] = maze[x][y] | (1 << (i + 2));
                maze[nx][ny] = maze[nx][ny] | (1 << (i + 2));

                // Push the neighbor cell onto the stack
                stack[stack_top++] = nx + ny * MAZE_WIDTH;
            }
        }
    }
}

// Print the maze to the console
void print_maze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            if (maze[i][j] == ENTRY) {
                printf("E ");
            } else if (maze[i][j] == EXIT) {
                printf("X ");
            } else if (maze[i][j] == WALL) {
                printf("# ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();
    return 0;
}