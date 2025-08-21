//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define maze cell types
#define CELL_EMPTY ' '
#define CELL_WALL '#'
#define CELL_START 'S'
#define CELL_END 'E'

// Define directions
#define DIR_NORTH 0
#define DIR_EAST 1
#define DIR_SOUTH 2
#define DIR_WEST 3

// Create the maze
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL},
    {CELL_WALL, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_WALL},
    {CELL_WALL, CELL_EMPTY, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_EMPTY, CELL_WALL, CELL_EMPTY, CELL_WALL},
    {CELL_WALL, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_WALL},
    {CELL_WALL, CELL_EMPTY, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_EMPTY, CELL_WALL},
    {CELL_WALL, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_WALL},
    {CELL_WALL, CELL_EMPTY, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_EMPTY, CELL_WALL},
    {CELL_WALL, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_EMPTY, CELL_WALL},
    {CELL_WALL, CELL_EMPTY, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_EMPTY, CELL_WALL},
    {CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL, CELL_WALL}
};

// Define the start and end positions
int start_row, start_col, end_row, end_col;

// Define the current position
int curr_row, curr_col, curr_dir;

// Define the visited array
bool visited[MAZE_HEIGHT][MAZE_WIDTH][4];

// Function to determine if the given position is valid
bool is_valid(int row, int col) {
    return row >= 0 && row < MAZE_HEIGHT && col >= 0 && col < MAZE_WIDTH && maze[row][col] != CELL_WALL;
}

// Function to find the next position in the given direction
void find_next_position(int dir) {
    switch (dir) {
        case DIR_NORTH:
            curr_row--;
            break;
        case DIR_EAST:
            curr_col++;
            break;
        case DIR_SOUTH:
            curr_row++;
            break;
        case DIR_WEST:
            curr_col--;
            break;
    }
}

// Function to check if the current position is the end position
bool is_end() {
    return curr_row == end_row && curr_col == end_col;
}

// Function to backtrack and find a new path
bool backtrack() {
    // Mark the current position as visited
    visited[curr_row][curr_col][curr_dir] = true;

    // If the current position is the end position, return true
    if (is_end()) {
        return true;
    }

    // Try all possible directions
    for (int i = 0; i < 4; i++) {
        // Check if the direction is valid
        if (is_valid(curr_row, curr_col)) {
            // Set the current direction
            curr_dir = i;

            // Find the next position
            find_next_position(i);

            // Recursively backtrack
            if (backtrack()) {
                return true;
            }
        }
    }

    // If no valid directions were found, backtrack to the previous position
    visited[curr_row][curr_col][curr_dir] = false;
    find_next_position((curr_dir + 2) % 4);

    return false;
}

// Function to find the path through the maze
bool find_path() {
    // Find the starting position
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (maze[i][j] == CELL_START) {
                curr_row = i;
                curr_col = j;
            }
        }
    }

    // Find the ending position
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (maze[i][j] == CELL_END) {
                end_row = i;
                end_col = j;
            }
        }
    }

    // Backtrack to find a path
    return backtrack();
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Find the path through the maze
    if (find_path()) {
        printf("Path found!\n");
        print_maze();
    } else {
        printf("No path found.\n");
    }

    return 0;
}