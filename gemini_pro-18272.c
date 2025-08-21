//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 25

// Cell types
#define EMPTY 0
#define WALL 1
#define VISITED 2

// Direction constants
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Maze data structure
struct Maze {
    int width;
    int height;
    int cells[WIDTH][HEIGHT];
};

// Function to create a new maze
struct Maze* create_maze(int width, int height) {
    // Allocate memory for the maze
    struct Maze* maze = malloc(sizeof(struct Maze));
    maze->width = width;
    maze->height = height;

    // Initialize the cells to empty
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            maze->cells[i][j] = EMPTY;
        }
    }

    // Create the maze using a depth-first search algorithm
    dfs(maze, 0, 0);

    // Return the maze
    return maze;
}

// Function to perform a depth-first search on the maze
void dfs(struct Maze* maze, int x, int y) {
    // Mark the current cell as visited
    maze->cells[x][y] = VISITED;

    // Get a list of all the unvisited neighbors of the current cell
    int neighbors[4];
    int num_neighbors = 0;
    if (x > 0 && maze->cells[x-1][y] == EMPTY) {
        neighbors[num_neighbors++] = NORTH;
    }
    if (y > 0 && maze->cells[x][y-1] == EMPTY) {
        neighbors[num_neighbors++] = EAST;
    }
    if (x < maze->width-1 && maze->cells[x+1][y] == EMPTY) {
        neighbors[num_neighbors++] = SOUTH;
    }
    if (y < maze->height-1 && maze->cells[x][y+1] == EMPTY) {
        neighbors[num_neighbors++] = WEST;
    }

    // If there are no unvisited neighbors, return
    if (num_neighbors == 0) {
        return;
    }

    // Choose a random neighbor to visit next
    int next_direction = neighbors[rand() % num_neighbors];

    // Visit the next neighbor
    switch (next_direction) {
        case NORTH:
            dfs(maze, x-1, y);
            break;
        case EAST:
            dfs(maze, x, y-1);
            break;
        case SOUTH:
            dfs(maze, x+1, y);
            break;
        case WEST:
            dfs(maze, x, y+1);
            break;
    }

    // Create a wall between the current cell and the next cell
    switch (next_direction) {
        case NORTH:
            maze->cells[x][y] = WALL;
            maze->cells[x-1][y] = WALL;
            break;
        case EAST:
            maze->cells[x][y] = WALL;
            maze->cells[x][y-1] = WALL;
            break;
        case SOUTH:
            maze->cells[x][y] = WALL;
            maze->cells[x+1][y] = WALL;
            break;
        case WEST:
            maze->cells[x][y] = WALL;
            maze->cells[x][y+1] = WALL;
            break;
    }
}

// Function to print the maze to the console
void print_maze(struct Maze* maze) {
    for (int i = 0; i < maze->width; i++) {
        for (int j = 0; j < maze->height; j++) {
            switch (maze->cells[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case VISITED:
                    printf(".");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to free the memory allocated for the maze
void free_maze(struct Maze* maze) {
    free(maze);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new maze
    struct Maze* maze = create_maze(WIDTH, HEIGHT);

    // Print the maze to the console
    print_maze(maze);

    // Free the memory allocated for the maze
    free_maze(maze);

    return 0;
}