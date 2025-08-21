//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maze as a 2D array of booleans
bool maze[10][10];

// Initialize the maze to all false (unexplored)
void init_maze(void) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = false;
        }
    }
}

// Print the current state of the maze
void print_maze(void) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (maze[i][j]) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Recursive function to find a path through the maze
void find_path(int start_x, int start_y, int end_x, int end_y) {
    // Base case: if we have reached the end of the maze, we have found a path
    if (start_x == end_x && start_y == end_y) {
        printf("Path found from (%d, %d) to (%d, %d)\n", start_x, start_y, end_x, end_y);
        return;
    }

    // Otherwise, try all possible moves in the current direction and recursively call
    // find_path on the new position
    int dx = 0; // Direction in the x-axis
    int dy = 0; // Direction in the y-axis

    // Check for valid moves in each direction
    if (start_x > 0 &&!maze[start_x - 1][start_y]) {
        dx = -1;
    }
    if (start_x < 9 &&!maze[start_x + 1][start_y]) {
        dx = 1;
    }
    if (start_y > 0 &&!maze[start_x][start_y - 1]) {
        dy = -1;
    }
    if (start_y < 9 &&!maze[start_x][start_y + 1]) {
        dy = 1;
    }

    // If we found a valid move in both directions, try both
    if (dx!= 0 && dy!= 0) {
        find_path(start_x + dx, start_y + dy, end_x, end_y);
    } else if (dx!= 0) {
        find_path(start_x + dx, start_y, end_x, end_y);
    } else if (dy!= 0) {
        find_path(start_x, start_y + dy, end_x, end_y);
    }
}

// Main function
int main(void) {
    init_maze(); // Initialize the maze

    // Set the start and end positions
    int start_x = 0;
    int start_y = 0;
    int end_x = 9;
    int end_y = 9;

    // Find a path through the maze
    find_path(start_x, start_y, end_x, end_y);

    // Print the final state of the maze
    print_maze();

    return 0;
}