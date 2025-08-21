//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Declare the maze and its dimensions
char maze[10][10] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', ' ', '#', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', ' ', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', ' ', '#', ' ', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', '#', ' ', '#', '#', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
};

int mazeWidth = 10;
int mazeHeight = 10;

// Declare the starting and ending coordinates
int startx = 1;
int starty = 1;
int endx = 8;
int endy = 8;

// Declare the function to find the path through the maze
int findPath(int x, int y) {
    // Check if we have reached the end of the maze
    if (x == endx && y == endy) {
        return 1;
    }

    // Check if the current cell is a wall
    if (maze[x][y] == '#') {
        return 0;
    }

    // Mark the current cell as visited
    maze[x][y] = '*';

    // Recursively search for a path from each of the four adjacent cells
    int pathFound = findPath(x + 1, y) || findPath(x - 1, y) || findPath(x, y + 1) || findPath(x, y - 1);

    // If a path was found, return true
    if (pathFound) {
        return 1;
    }

    // If no path was found, unmark the current cell as visited
    maze[x][y] = ' ';

    // Return false
    return 0;
}

// Main function
int main() {
    // Find the path through the maze
    int pathFound = findPath(startx, starty);

    // Print the result
    if (pathFound) {
        printf("A path was found!\n");
    } else {
        printf("No path was found.\n");
    }

    // Print the maze
    for (int i = 0; i < mazeHeight; i++) {
        for (int j = 0; j < mazeWidth; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}