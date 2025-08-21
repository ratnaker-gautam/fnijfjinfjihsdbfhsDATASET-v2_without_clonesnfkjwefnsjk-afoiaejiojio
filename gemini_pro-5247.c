//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze data type
typedef struct {
    char maze[MAZE_WIDTH][MAZE_HEIGHT];
    int start_x;
    int start_y;
    int end_x;
    int end_y;
} Maze;

// Function to initialize the maze
void initialize_maze(Maze *maze) {
    // Set the maze walls
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            if (i == 0 || i == MAZE_WIDTH - 1 || j == 0 || j == MAZE_HEIGHT - 1) {
                maze->maze[i][j] = '*';
            } else {
                maze->maze[i][j] = ' ';
            }
        }
    }

    // Set the start and end points
    maze->start_x = 1;
    maze->start_y = 1;
    maze->end_x = MAZE_WIDTH - 2;
    maze->end_y = MAZE_HEIGHT - 2;
}

// Function to print the maze
void print_maze(Maze *maze) {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            printf("%c", maze->maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find the path through the maze using a depth-first search
bool find_path(Maze *maze, int x, int y) {
    // Check if we have reached the end of the maze
    if (x == maze->end_x && y == maze->end_y) {
        return true;
    }

    // Mark the current cell as visited
    maze->maze[x][y] = '+';

    // Try all possible moves from the current cell
    bool found_path = false;
    if (maze->maze[x - 1][y] != '*' && !found_path) {
        found_path = find_path(maze, x - 1, y);
    }
    if (maze->maze[x + 1][y] != '*' && !found_path) {
        found_path = find_path(maze, x + 1, y);
    }
    if (maze->maze[x][y - 1] != '*' && !found_path) {
        found_path = find_path(maze, x, y - 1);
    }
    if (maze->maze[x][y + 1] != '*' && !found_path) {
        found_path = find_path(maze, x, y + 1);
    }

    // If we didn't find a path from the current cell, then mark it as unvisited
    if (!found_path) {
        maze->maze[x][y] = ' ';
    }

    // Return whether or not we found a path
    return found_path;
}

int main() {
    // Create a maze
    Maze maze;
    initialize_maze(&maze);

    // Print the maze
    print_maze(&maze);

    // Find the path through the maze
    bool found_path = find_path(&maze, maze.start_x, maze.start_y);

    // Print the maze with the path marked
    print_maze(&maze);

    // Return the result
    return found_path ? 0 : 1;
}