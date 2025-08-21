//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 7

// Define the maze structure
char maze[SIZE][SIZE] = {
    {'#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', '#', ' ', ' ', '#'},
    {'#', ' ', '#', '#', ' ', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#'}
};

// Function prototypes
void printMaze();
int findPath(int x, int y);
int isSafe(int x, int y);
void markPath(int x, int y);

// Main function
int main() {
    printf("Maze:\n");
    printMaze();

    if (findPath(1, 1)) {
        printf("Path found:\n");
        printMaze();
    } else {
        printf("No path found.\n");
    }

    return 0;
}

// Function to print the maze
void printMaze() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to recursively find the path
int findPath(int x, int y) {
    // Check if we reached the exit (bottom-right corner)
    if (x == SIZE - 2 && y == SIZE - 2) {
        maze[x][y] = '*'; // Mark exit
        return 1;
    }

    // If the current position is safe
    if (isSafe(x, y)) {
        // Mark the current cell as part of the path
        maze[x][y] = '*';

        // Move in all directions: down, right, up, left
        if (findPath(x + 1, y) || findPath(x, y + 1) || 
            findPath(x - 1, y) || findPath(x, y - 1)) {
            return 1;
        }

        // Unmark if none of the moves led to a solution
        maze[x][y] = ' ';
    }
    
    return 0; // No path found from current position
}

// Function to check if the cell is safe to enter
int isSafe(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && maze[x][y] == ' ');
}

// Function to mark the path (not used but here for completeness)
void markPath(int x, int y) {
    maze[x][y] = '*'; // For marking purposes
}