//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Maze dimensions
#define WIDTH 21
#define HEIGHT 21

// Cell types
#define WALL '#'
#define PATH ' '

// Direction constants
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to create a new maze
char** create_maze() {
    // Allocate memory for the maze
    char** maze = malloc(HEIGHT * sizeof(char*));
    for (int i = 0; i < HEIGHT; i++) {
        maze[i] = malloc(WIDTH * sizeof(char));
    }

    // Initialize the maze with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }

    // Create the starting point
    maze[1][1] = PATH;

    // Generate the maze recursively
    generate_maze(maze, 1, 1);

    return maze;
}

// Function to generate the maze recursively
void generate_maze(char** maze, int x, int y) {
    // Mark the current cell as visited
    maze[y][x] = PATH;

    // Get a list of unvisited neighbors
    int neighbors[4];
    int num_neighbors = 0;
    if (maze[y - 1][x] == WALL) {
        neighbors[num_neighbors++] = NORTH;
    }
    if (maze[y][x + 1] == WALL) {
        neighbors[num_neighbors++] = EAST;
    }
    if (maze[y + 1][x] == WALL) {
        neighbors[num_neighbors++] = SOUTH;
    }
    if (maze[y][x - 1] == WALL) {
        neighbors[num_neighbors++] = WEST;
    }

    // While there are unvisited neighbors
    while (num_neighbors > 0) {
        // Choose a random neighbor
        int direction = neighbors[rand_range(0, num_neighbors - 1)];

        // Remove the neighbor from the list
        for (int i = 0; i < num_neighbors; i++) {
            if (neighbors[i] == direction) {
                neighbors[i] = neighbors[num_neighbors - 1];
                num_neighbors--;
                break;
            }
        }

        // Move in the chosen direction
        switch (direction) {
            case NORTH:
                generate_maze(maze, x, y - 1);
                break;
            case EAST:
                generate_maze(maze, x + 1, y);
                break;
            case SOUTH:
                generate_maze(maze, x, y + 1);
                break;
            case WEST:
                generate_maze(maze, x - 1, y);
                break;
        }
    }
}

// Function to print the maze
void print_maze(char** maze) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to free the memory allocated for the maze
void free_maze(char** maze) {
    for (int i = 0; i < HEIGHT; i++) {
        free(maze[i]);
    }
    free(maze);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the maze
    char** maze = create_maze();

    // Print the maze
    print_maze(maze);

    // Free the memory allocated for the maze
    free_maze(maze);

    return 0;
}