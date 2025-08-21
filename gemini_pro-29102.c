//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ROWS 20
#define COLS 20

// Direction constants
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Cell type constants
#define WALL 0
#define SPACE 1

// Struct to represent a cell in the maze
typedef struct {
    bool visited;
    int walls[4]; // 0 (North), 1 (East), 2 (South), 3 (West)
} Cell;

// Function to initialize the maze
void initializeMaze(Cell maze[ROWS][COLS]) {
    // Set all cells to unvisited and all walls to true
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j].visited = false;
            for (int k = 0; k < 4; k++) {
                maze[i][j].walls[k] = true;
            }
        }
    }
}

// Function to generate a maze using the Depth-First Search algorithm
void generateMaze(Cell maze[ROWS][COLS]) {
    // Initialize the maze
    initializeMaze(maze);

    // Set the starting position
    int x = 0;
    int y = 0;

    // While there are still unvisited cells
    while (!maze[ROWS - 1][COLS - 1].visited) {
        // Mark the current cell as visited
        maze[y][x].visited = true;

        // Get a list of unvisited neighbors
        int neighbors[4];
        int numNeighbors = 0;
        if (y > 0 && !maze[y - 1][x].visited) {
            neighbors[numNeighbors++] = NORTH;
        }
        if (x < COLS - 1 && !maze[y][x + 1].visited) {
            neighbors[numNeighbors++] = EAST;
        }
        if (y < ROWS - 1 && !maze[y + 1][x].visited) {
            neighbors[numNeighbors++] = SOUTH;
        }
        if (x > 0 && !maze[y][x - 1].visited) {
            neighbors[numNeighbors++] = WEST;
        }

        // If there are unvisited neighbors
        if (numNeighbors > 0) {
            // Choose a random neighbor
            int neighbor = neighbors[rand() % numNeighbors];

            // Remove the wall between the current cell and the chosen neighbor
            switch (neighbor) {
                case NORTH:
                    maze[y][x].walls[NORTH] = false;
                    maze[y - 1][x].walls[SOUTH] = false;
                    break;
                case EAST:
                    maze[y][x].walls[EAST] = false;
                    maze[y][x + 1].walls[WEST] = false;
                    break;
                case SOUTH:
                    maze[y][x].walls[SOUTH] = false;
                    maze[y + 1][x].walls[NORTH] = false;
                    break;
                case WEST:
                    maze[y][x].walls[WEST] = false;
                    maze[y][x - 1].walls[EAST] = false;
                    break;
            }

            // Move to the chosen neighbor
            switch (neighbor) {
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
        }
        // If there are no unvisited neighbors, backtrack
        else {
            // Find the last visited neighbor
            int lastNeighbor = -1;
            for (int i = 0; i < 4; i++) {
                if (maze[y][x].walls[i] == false) {
                    lastNeighbor = i;
                }
            }

            // Move back to the last visited neighbor
            switch (lastNeighbor) {
                case NORTH:
                    y++;
                    break;
                case EAST:
                    x--;
                    break;
                case SOUTH:
                    y--;
                    break;
                case WEST:
                    x++;
                    break;
            }
        }
    }
}

// Function to print the maze
void printMaze(Cell maze[ROWS][COLS]) {
    // Print the top border
    printf("+");
    for (int i = 0; i < COLS; i++) {
        printf("---+");
    }
    printf("\n");

    // Print each row of the maze
    for (int i = 0; i < ROWS; i++) {
        // Print the left border
        printf("|");

        // Print the walls and spaces in the row
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j].walls[NORTH]) {
                printf("   |");
            } else {
                printf("    ");
            }
        }
        printf("\n");

        // Print the bottom border of the row
        printf("+");
        for (int j = 0; j < COLS; j++) {
            if (maze[i][j].walls[EAST]) {
                printf("---+");
            } else {
                printf("   +");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the maze
    Cell maze[ROWS][COLS];

    // Generate the maze
    generateMaze(maze);

    // Print the maze
    printMaze(maze);

    return 0;
}