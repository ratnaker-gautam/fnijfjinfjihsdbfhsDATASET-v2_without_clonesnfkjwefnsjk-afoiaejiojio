//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// The maze is represented as a 2D array of integers, where each cell can be either
// a wall or a space. The values 0 and 1 represent walls and spaces, respectively.
int maze[MAZE_WIDTH][MAZE_HEIGHT];

// This function initializes the maze with random values.
void initialize_maze() {
    // Seed the random number generator with the current time.
    srand((unsigned) time(NULL));

    // Loop through each cell in the maze and randomly assign it a value of 0 or 1.
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

// This function prints the maze to the console.
void print_maze() {
    // Loop through each row in the maze.
    for (int i = 0; i < MAZE_WIDTH; i++) {
        // Loop through each column in the row.
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            // Print the value of the cell.
            printf("%d", maze[i][j]);
        }
        // Print a newline character at the end of each row.
        printf("\n");
    }
}

// This function finds a path through the maze from the starting position to the ending
// position. The path is represented as a list of coordinates.
int find_path(int start_x, int start_y, int end_x, int end_y, int path[]) {
    // If the starting position is the same as the ending position, then we have found
    // a path.
    if (start_x == end_x && start_y == end_y) {
        return 1;
    }

    // If the starting position is a wall, then we cannot find a path.
    if (maze[start_x][start_y] == 0) {
        return 0;
    }

    // Mark the starting position as visited.
    maze[start_x][start_y] = 2;

    // Try to find a path in each of the four directions (up, down, left, right).
    int path_found = 0;
    if (start_x > 0 && find_path(start_x - 1, start_y, end_x, end_y, path)) {
        path_found = 1;
    } else if (start_x < MAZE_WIDTH - 1 && find_path(start_x + 1, start_y, end_x, end_y, path)) {
        path_found = 1;
    } else if (start_y > 0 && find_path(start_x, start_y - 1, end_x, end_y, path)) {
        path_found = 1;
    } else if (start_y < MAZE_HEIGHT - 1 && find_path(start_x, start_y + 1, end_x, end_y, path)) {
        path_found = 1;
    }

    // If a path was found, then add the starting position to the path.
    if (path_found) {
        path[0] = start_x;
        path[1] = start_y;
    }

    // Return whether or not a path was found.
    return path_found;
}

int main() {
    // Initialize the maze.
    initialize_maze();

    // Print the maze.
    print_maze();

    // Find a path through the maze.
    int path[2];
    int path_found = find_path(0, 0, MAZE_WIDTH - 1, MAZE_HEIGHT - 1, path);

    // If a path was found, then print it to the console.
    if (path_found) {
        printf("Path found: (%d, %d)\n", path[0], path[1]);
    } else {
        printf("No path found.\n");
    }

    return 0;
}