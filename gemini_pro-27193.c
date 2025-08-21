//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze data structure
typedef struct Maze {
    char grid[MAZE_WIDTH][MAZE_HEIGHT];
    int start_x;
    int start_y;
    int end_x;
    int end_y;
} Maze;

// Function to initialize the maze
void initialize_maze(Maze *maze) {
    // Set the maze grid to all walls
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze->grid[i][j] = '#';
        }
    }

    // Create the maze entrance and exit
    maze->start_x = 0;
    maze->start_y = 0;
    maze->end_x = MAZE_WIDTH - 1;
    maze->end_y = MAZE_HEIGHT - 1;

    // Create some walls in the maze
    maze->grid[1][1] = '#';
    maze->grid[2][2] = '#';
    maze->grid[3][3] = '#';
    maze->grid[4][4] = '#';
    maze->grid[5][5] = '#';
}

// Function to print the maze
void print_maze(Maze *maze) {
    // Print the top border
    printf("+");
    for (int i = 0; i < MAZE_WIDTH; i++) {
        printf("--");
    }
    printf("+\n");

    // Print the maze grid
    for (int i = 0; i < MAZE_WIDTH; i++) {
        printf("|");
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            printf("%c", maze->grid[i][j]);
        }
        printf("|\n");
    }

    // Print the bottom border
    printf("+");
    for (int i = 0; i < MAZE_WIDTH; i++) {
        printf("--");
    }
    printf("+\n");
}

// Function to find the path through the maze using Depth-First Search
bool find_path(Maze *maze, int x, int y) {
    // Check if we have reached the end of the maze
    if (x == maze->end_x && y == maze->end_y) {
        return true;
    }

    // Mark the current cell as visited
    maze->grid[x][y] = '.';

    // Check if we can move north
    if (x > 0 && maze->grid[x-1][y] != '#') {
        if (find_path(maze, x-1, y)) {
            return true;
        }
    }

    // Check if we can move east
    if (y < MAZE_WIDTH - 1 && maze->grid[x][y+1] != '#') {
        if (find_path(maze, x, y+1)) {
            return true;
        }
    }

    // Check if we can move south
    if (x < MAZE_HEIGHT - 1 && maze->grid[x+1][y] != '#') {
        if (find_path(maze, x+1, y)) {
            return true;
        }
    }

    // Check if we can move west
    if (y > 0 && maze->grid[x][y-1] != '#') {
        if (find_path(maze, x, y-1)) {
            return true;
        }
    }

    // No path was found, backtrack
    maze->grid[x][y] = '#';
    return false;
}
int main() {
    // Create a new maze
    Maze maze;

    // Initialize the maze
    initialize_maze(&maze);

    // Print the maze
    print_maze(&maze);

    // Find the path through the maze
    bool path_found = find_path(&maze, maze.start_x, maze.start_y);

    // Print the path
    if (path_found) {
        printf("Path found!\n");
        print_maze(&maze);
    } else {
        printf("No path found.\n");
    }

    return 0;
}