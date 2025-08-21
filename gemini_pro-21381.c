//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Define the directions
#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

// Define the maze layout
char maze[10][10] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', ' ', '#', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', ' ', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', ' ', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

// Define the starting and ending points
int start_x = 1;
int start_y = 1;
int end_x = 8;
int end_y = 8;

// Function to find the path through the maze
int find_path(int x, int y, int direction) {
    // Check if we have reached the end
    if (x == end_x && y == end_y) {
        return 1;
    }

    // Try all possible directions
    for (int i = direction; i < 4; i++) {
        int next_x = x;
        int next_y = y;

        // Determine the next position based on the direction
        switch (i) {
            case UP:
                next_y--;
                break;
            case RIGHT:
                next_x++;
                break;
            case DOWN:
                next_y++;
                break;
            case LEFT:
                next_x--;
                break;
        }

        // Check if the next position is valid
        if (maze[next_y][next_x] == ' ') {
            // Mark the next position as visited
            maze[next_y][next_x] = '*';

            // Recursively call the find_path function
            if (find_path(next_x, next_y, i)) {
                return 1;
            }

            // Unmark the next position as visited
            maze[next_y][next_x] = ' ';
        }
    }

    // No path was found
    return 0;
}

// Main function
int main() {
    // Find the path through the maze
    int found = find_path(start_x, start_y, UP);

    // Print the result
    if (found) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}