//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

// Define the directions
enum direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// Define the cell structure
struct cell {
    bool walls[4]; // North, east, south, west
    bool visited;
};

// Create the maze
struct cell maze[MAZE_WIDTH][MAZE_HEIGHT];

// Initialize the maze
void init_maze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j].visited = false;
            for (int k = 0; k < 4; k++) {
                maze[i][j].walls[k] = true;
            }
        }
    }
}

// Generate the maze using depth-first search
void generate_maze() {
    // Initialize the stack
    int stack[MAZE_WIDTH * MAZE_HEIGHT];
    int top = 0;

    // Push the starting cell onto the stack
    stack[top++] = 0;

    // While the stack is not empty
    while (top > 0) {
        // Pop the top cell from the stack
        int cell = stack[--top];

        // Mark the cell as visited
        maze[cell / MAZE_WIDTH][cell % MAZE_HEIGHT].visited = true;

        // Get the current cell's coordinates
        int x = cell / MAZE_WIDTH;
        int y = cell % MAZE_HEIGHT;

        // Get a list of unvisited neighbors
        int neighbors[4];
        int num_neighbors = 0;
        for (int i = 0; i < 4; i++) {
            int nx = x + (i % 2 == 0 ? (i - 1) : 0);
            int ny = y + (i % 2 == 1 ? (i - 2) : 0);
            if (nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT && !maze[nx][ny].visited) {
                neighbors[num_neighbors++] = nx * MAZE_WIDTH + ny;
            }
        }

        // If there are unvisited neighbors
        if (num_neighbors > 0) {
            // Choose a random neighbor
            int neighbor = neighbors[rand() % num_neighbors];

            // Push the neighbor onto the stack
            stack[top++] = neighbor;

            // Break the wall between the current cell and the neighbor
            int dx = (neighbor / MAZE_WIDTH) - x;
            int dy = (neighbor % MAZE_HEIGHT) - y;
            maze[x][y].walls[dx + 1] = false;
            maze[neighbor / MAZE_WIDTH][neighbor % MAZE_HEIGHT].walls[dx * -1 + 1] = false;
        }
    }
}

// Print the maze
void print_maze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            printf("+");
            for (int k = 0; k < 4; k++) {
                printf(maze[i][j].walls[k] ? "---" : "   ");
            }
            printf("+");
        }
        printf("\n");
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            printf("|");
            for (int k = 0; k < 4; k++) {
                printf(maze[i][j].walls[k] ? "   " : " | ");
            }
            printf("|");
        }
        printf("\n");
    }
    printf("+\n");
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the maze
    init_maze();

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}