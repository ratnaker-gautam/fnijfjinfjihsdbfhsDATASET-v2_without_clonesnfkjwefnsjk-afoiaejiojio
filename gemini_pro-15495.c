//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAZE_SIZE 10  // Size of the maze
#define START_X 0    // Starting position (x-coordinate)
#define START_Y 0    // Starting position (y-coordinate)
#define END_X 9      // Ending position (x-coordinate)
#define END_Y 9      // Ending position (y-coordinate)

// Maze representation
char maze[MAZE_SIZE][MAZE_SIZE] = {
    { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' },
    { '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#' },
    { '#', ' ', '#', '#', '#', ' ', '#', '#', ' ', '#' },
    { '#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#' },
    { '#', ' ', '#', ' ', '#', '#', ' ', '#', ' ', '#' },
    { '#', ' ', '#', ' ', ' ', ' ', ' ', '#', ' ', '#' },
    { '#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#' },
    { '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#' },
    { '#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#' },
    { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' }
};

// Visited cells
bool visited[MAZE_SIZE][MAZE_SIZE];

// Path cells
int path[MAZE_SIZE][MAZE_SIZE];

// Directions
int dx[] = { -1, 0, 1, 0 };
int dy[] = { 0, 1, 0, -1 };

// Check if a cell is valid
bool is_valid(int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] != '#');
}

// Check if a cell is visited
bool is_visited(int x, int y) {
    return visited[x][y];
}

// Check if a cell is part of the path
bool is_path(int x, int y) {
    return path[x][y];
}

// Mark a cell as visited
void mark_visited(int x, int y) {
    visited[x][y] = true;
}

// Mark a cell as part of the path
void mark_path(int x, int y) {
    path[x][y] = true;
}

// Find the path from the starting position to the ending position
bool find_path(int x, int y) {
    // Check if we have reached the ending position
    if (x == END_X && y == END_Y) {
        return true;
    }

    // Mark the current cell as visited
    mark_visited(x, y);

    // Try all possible directions
    for (int i = 0; i < 4; i++) {
        int next_x = x + dx[i];
        int next_y = y + dy[i];

        // Check if the next cell is valid and has not been visited
        if (is_valid(next_x, next_y) && !is_visited(next_x, next_y)) {
            // Recursively find the path from the next cell
            if (find_path(next_x, next_y)) {
                // Mark the current cell as part of the path
                mark_path(x, y);
                return true;
            }
        }
    }

    // If no path was found from the current cell, backtrack
    return false;
}

// Print the maze with the path
void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == '#' || is_path(i, j)) {
                printf("%c", maze[i][j]);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Find the path
    if (find_path(START_X, START_Y)) {
        printf("Path found:\n");
        print_maze();
    } else {
        printf("No path found.\n");
    }

    return 0;
}