//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the maze
#define WIDTH 20
#define HEIGHT 20

// Define the possible directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the cell structure
typedef struct cell {
    int visited;
    int walls[4];
} cell;

// Create the maze
cell maze[HEIGHT][WIDTH];

// Initialize the maze
void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j].visited = 0;
            maze[i][j].walls[NORTH] = 1;
            maze[i][j].walls[EAST] = 1;
            maze[i][j].walls[SOUTH] = 1;
            maze[i][j].walls[WEST] = 1;
        }
    }
}

// Print the maze
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j].walls[NORTH]) {
                printf("+---");
            } else {
                printf("+   ");
            }
        }
        printf("+\n");
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j].walls[WEST]) {
                printf("|   ");
            } else {
                printf("    ");
            }
        }
        printf("|\n");
    }
    for (int j = 0; j < WIDTH; j++) {
        printf("+---");
    }
    printf("+\n");
}

// Generate the maze
void generate_maze() {
    // Set the starting cell
    int x = 0;
    int y = 0;

    // While there are still unvisited cells
    while (1) {
        // Mark the current cell as visited
        maze[y][x].visited = 1;

        // Get a list of unvisited neighbors
        int neighbors[4];
        int num_neighbors = 0;
        if (y > 0 && !maze[y - 1][x].visited) {
            neighbors[num_neighbors++] = NORTH;
        }
        if (x < WIDTH - 1 && !maze[y][x + 1].visited) {
            neighbors[num_neighbors++] = EAST;
        }
        if (y < HEIGHT - 1 && !maze[y + 1][x].visited) {
            neighbors[num_neighbors++] = SOUTH;
        }
        if (x > 0 && !maze[y][x - 1].visited) {
            neighbors[num_neighbors++] = WEST;
        }

        // If there are no unvisited neighbors, backtrack
        if (num_neighbors == 0) {
            // Find the last visited cell
            while (!maze[y][x].visited) {
                x--;
                if (x < 0) {
                    x = WIDTH - 1;
                    y--;
                }
            }
        } else {
            // Choose a random unvisited neighbor
            int direction = neighbors[rand() % num_neighbors];

            // Remove the wall between the current cell and the neighbor
            switch (direction) {
                case NORTH:
                    maze[y][x].walls[NORTH] = 0;
                    maze[y - 1][x].walls[SOUTH] = 0;
                    y--;
                    break;
                case EAST:
                    maze[y][x].walls[EAST] = 0;
                    maze[y][x + 1].walls[WEST] = 0;
                    x++;
                    break;
                case SOUTH:
                    maze[y][x].walls[SOUTH] = 0;
                    maze[y + 1][x].walls[NORTH] = 0;
                    y++;
                    break;
                case WEST:
                    maze[y][x].walls[WEST] = 0;
                    maze[y][x - 1].walls[EAST] = 0;
                    x--;
                    break;
            }
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the maze
    init_maze();

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}