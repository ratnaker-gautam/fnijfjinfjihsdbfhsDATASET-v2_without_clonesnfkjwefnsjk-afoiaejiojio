//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Dimensions of the maze
#define WIDTH 50
#define HEIGHT 50

// Characters used in the maze
#define WALL '#'
#define FLOOR '.'
#define START 'S'
#define END 'E'

// Structure to represent a cell in the maze
typedef struct cell {
    char c;
    bool visited;
} cell;

// Array to store the maze
cell maze[HEIGHT][WIDTH];

// Function to initialize the maze
void init_maze() {
    // Set all cells to walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j].c = WALL;
            maze[i][j].visited = false;
        }
    }

    // Set the starting cell
    maze[0][0].c = START;

    // Set the ending cell
    maze[HEIGHT - 1][WIDTH - 1].c = END;
}

// Function to generate a maze using a recursive backtracking algorithm
void generate_maze(int x, int y) {
    // Mark the current cell as visited
    maze[x][y].visited = true;

    // Choose a random direction to move in
    int directions[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int index = rand() % 4;
        int tmp = directions[index];
        directions[index] = directions[i];
        directions[i] = tmp;
    }

    // Try each direction in random order
    for (int i = 0; i < 4; i++) {
        int dx = 0;
        int dy = 0;

        switch (directions[i]) {
            case 0:
                dx = -1;
                break;
            case 1:
                dy = -1;
                break;
            case 2:
                dx = 1;
                break;
            case 3:
                dy = 1;
                break;
        }

        // Check if the cell in the chosen direction is within the maze and has not been visited
        if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT && !maze[x + dx][y + dy].visited) {
            // Remove the wall between the current cell and the cell in the chosen direction
            maze[x][y].c = FLOOR;
            maze[x + dx][y + dy].c = FLOOR;

            // Recursively generate the maze from the cell in the chosen direction
            generate_maze(x + dx, y + dy);
        }
    }
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j].c);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the maze
    init_maze();

    // Generate the maze
    generate_maze(0, 0);

    // Print the maze
    print_maze();

    return 0;
}