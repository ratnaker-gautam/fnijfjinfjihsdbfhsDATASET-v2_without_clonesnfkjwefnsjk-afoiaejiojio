//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Structure to represent a cell in the maze
typedef struct {
    int x;
    int y;
    int walls;  // Bitmask of walls: 1 = wall present, 0 = wall absent
} Cell;

// Structure to represent the maze
typedef struct {
    Cell grid[MAZE_WIDTH][MAZE_HEIGHT];
} Maze;

// Function to initialize the maze
void init_maze(Maze *maze) {
    // Set all walls to present
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze->grid[i][j].walls = 0b1111;
        }
    }
}

// Function to generate the maze using depth-first search
void generate_maze(Maze *maze) {
    // Initialize the stack
    char stack[MAZE_WIDTH * MAZE_HEIGHT];
    int top = -1;

    // Start at a random cell
    srand(time(NULL));
    int x = rand() % MAZE_WIDTH;
    int y = rand() % MAZE_HEIGHT;

    // Push the cell onto the stack
    stack[++top] = x;
    stack[++top] = y;

    // While the stack is not empty
    while (top >= 0) {
        // Pop the cell from the stack
        x = stack[top--];
        y = stack[top--];

        // If the cell has not been visited
        if (maze->grid[x][y].walls == 0b1111) {
            // Mark the cell as visited
            maze->grid[x][y].walls = 0b0000;

            // Get a list of neighboring cells
            int neighbors[4][2] = { {x-1, y}, {x+1, y}, {x, y-1}, {x, y+1} };

            // Shuffle the list of neighbors
            for (int i = 0; i < 4; i++) {
                int j = rand() % 4;
                int tmp[2] = { neighbors[i][0], neighbors[i][1] };
                neighbors[i][0] = neighbors[j][0];
                neighbors[i][1] = neighbors[j][1];
                neighbors[j][0] = tmp[0];
                neighbors[j][1] = tmp[1];
            }

            // For each neighbor
            for (int i = 0; i < 4; i++) {
                // If the neighbor is within the bounds of the maze
                if (neighbors[i][0] >= 0 && neighbors[i][0] < MAZE_WIDTH &&
                    neighbors[i][1] >= 0 && neighbors[i][1] < MAZE_HEIGHT) {
                    // If the neighbor has not been visited
                    if (maze->grid[neighbors[i][0]][neighbors[i][1]].walls == 0b1111) {
                        // Push the neighbor onto the stack
                        stack[++top] = neighbors[i][0];
                        stack[++top] = neighbors[i][1];
                    } else {
                        // Remove the wall between the cell and the neighbor
                        int dx = neighbors[i][0] - x;
                        int dy = neighbors[i][1] - y;
                        maze->grid[x][y].walls &= ~(1 << (dx + dy + 1));
                        maze->grid[neighbors[i][0]][neighbors[i][1]].walls &= ~(1 << (dx + dy + 3));
                    }
                }
            }
        }
    }
}

// Function to print the maze
void print_maze(Maze *maze) {
    // Print the top border
    printf("   ");
    for (int i = 0; i < MAZE_WIDTH; i++) {
        printf("+---");
    }
    printf("+\n");

    // Print the maze
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        printf("   ");
        for (int j = 0; j < MAZE_WIDTH; j++) {
            // Print the left wall
            if (maze->grid[j][i].walls & 1) {
                printf("|   ");
            } else {
                printf("    ");
            }
        }
        printf("|\n   ");
        for (int j = 0; j < MAZE_WIDTH; j++) {
            // Print the bottom wall
            if (maze->grid[j][i].walls & 8) {
                printf("+---");
            } else {
                printf("+   ");
            }
        }
        printf("+\n");
    }
}

int main() {
    // Create a new maze
    Maze maze;

    // Initialize the maze
    init_maze(&maze);

    // Generate the maze
    generate_maze(&maze);

    // Print the maze
    print_maze(&maze);

    return 0;
}