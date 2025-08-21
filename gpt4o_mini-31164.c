//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

// Directions for moving in the maze
int directions[4][2] = {
    {0, 1},  // right
    {1, 0},  // down
    {0, -1}, // left
    {-1, 0}  // up
};

// Function to display the maze
void displayMaze(int maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j] == 1)
                printf(" # ");
            else if (maze[i][j] == 2)
                printf(" . ");
            else
                printf("   ");
        }
        printf("\n");
    }
}

// Function to perform DFS to find the exit
int findPath(int maze[SIZE][SIZE], int x, int y, int exitX, int exitY) {
    // Check bounds and whether current position is valid
    if (x < 0 || y < 0 || x >= SIZE || y >= SIZE || maze[x][y] != 0)
        return 0;

    // Mark the cell as part of the path
    maze[x][y] = 2;

    // If we've reached the exit
    if (x == exitX && y == exitY) {
        return 1;
    }

    // Explore the available directions
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        if (findPath(maze, newX, newY, exitX, exitY)) {
            return 1;
        }
    }

    // Undo the move (backtrack)
    maze[x][y] = 0;
    return 0;
}

int main() {
    // Define a simple maze
    int maze[SIZE][SIZE] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 1, 1, 0}
    };

    int startX = 0, startY = 0; // starting position
    int exitX = 4, exitY = 4;   // exit position

    printf("Original Maze:\n");
    displayMaze(maze);

    if (findPath(maze, startX, startY, exitX, exitY)) {
        printf("\nPath to the exit found:\n");
        displayMaze(maze);
    } else {
        printf("No path to the exit exists.\n");
    }

    return 0;
}