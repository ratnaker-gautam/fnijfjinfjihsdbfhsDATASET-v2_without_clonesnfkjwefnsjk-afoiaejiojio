//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the dimensions of the maze
#define ROWS 10
#define COLS 10

// Define the maze layout with walls (0) and open spaces (1)
int maze[ROWS][COLS] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 0, 0},
    {0, 1, 0, 0, 1, 1, 0, 1, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 0, 0},
    {0, 1, 0, 1, 0, 1, 0, 1, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 0, 0},
    {0, 1, 0, 0, 0, 1, 1, 1, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

// Define the starting point of the maze
int start_row = 1;
int start_col = 1;

// Define the ending point of the maze
int end_row = ROWS - 2;
int end_col = COLS - 2;

// Function to check if a position is a valid move
bool is_valid_move(int row, int col) {
    return row >= 0 && row < ROWS && col >= 0 && col < COLS && maze[row][col] == 1;
}

// Function to find a path through the maze using depth-first search
void find_path(int row, int col) {
    // Mark the current position as visited
    maze[row][col] = 2;

    // Exit condition: we found the end!
    if (row == end_row && col == end_col) {
        printf("Congratulations! You found a path through the maze.\n");
        return;
    }

    // Check if we can move east
    if (is_valid_move(row, col + 1)) {
        find_path(row, col + 1);
    }

    // Check if we can move south
    if (is_valid_move(row + 1, col)) {
        find_path(row + 1, col);
    }

    // Check if we can move west
    if (is_valid_move(row, col - 1)) {
        find_path(row, col - 1);
    }

    // Check if we can move north
    if (is_valid_move(row - 1, col)) {
        find_path(row - 1, col);
    }

    // If none of the moves were valid, we backtrack
    maze[row][col] = 1;
}

int main() {
    // Welcome the user to the maze adventure
    printf("Welcome to the Maze Route Finder!\n");
    printf("Let's help you navigate through this labyrinth and find the exit.\n");

    // Call the path-finding function
    find_path(start_row, start_col);

    return 0;
}