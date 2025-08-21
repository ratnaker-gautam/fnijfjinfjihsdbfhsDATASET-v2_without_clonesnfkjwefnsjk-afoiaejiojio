//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: lively
#include <stdio.h>
#include <stdbool.h>

#define N 5 // Height of the maze
#define M 5 // Width of the maze

// Representing the maze, 1 for walls and 0 for paths
int maze[N][M] = {
    { 1, 1, 1, 1, 1 },
    { 1, 0, 0, 1, 0 },
    { 1, 0, 1, 0, 0 },
    { 1, 0, 0, 0, 1 },
    { 1, 1, 1, 0, 1 }
};

// Directions for moving in the maze: right, down, left, up
int moveX[4] = { 0, 1, 0, -1 };
int moveY[4] = { 1, 0, -1, 0 };

// Variables to track the start and exit points
int startX = 1, startY = 1; // Starting point at (1, 1)
int exitX = 3, exitY = 3;   // Exit point at (3, 3)

// Function to print the maze for visualization
void printMaze() {
    printf("Current Maze State:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (maze[i][j] == 1)
                printf("# "); // Walls
            else if (maze[i][j] == 2)
                printf("E "); // Exit
            else if (maze[i][j] == 3)
                printf("S "); // Start
            else
                printf(". "); // Free path
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if the current position is valid
bool isValid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < M && maze[x][y] == 0);
}

// Recursive function to find the exit
bool findExit(int x, int y) {
    // Mark the current position as part of the path
    maze[x][y] = 3; // Mark as visited with path indicator

    // Print the maze every time we move
    printMaze();

    // Check if we've reached the exit
    if (x == exitX && y == exitY) {
        maze[x][y] = 2; // mark the exit
        printMaze();
        return true;
    }

    // Explore all four directions
    for (int i = 0; i < 4; i++) {
        int newX = x + moveX[i];
        int newY = y + moveY[i];

        if (isValid(newX, newY)) {
            if (findExit(newX, newY)) {
                return true; // Exit found
            }
        }
    }

    // If reached here, no path found; backtrack
    maze[x][y] = 0; // Unmark, backtrack
    return false;
}

int main() {
    printf("Welcome to the Maze Route Finder!\n\n");
    printf("Start Position: (%d, %d)\n", startX, startY);
    printf("Exit Position: (%d, %d)\n\n", exitX, exitY);

    // Print the initial maze state
    printMaze();

    // Start the maze solving from the start position
    if (findExit(startX, startY)) {
        printf("Exit found! Congratulations!\n");
    } else {
        printf("No exits found! Looks like you're stuck in the maze!\n");
    }

    return 0;
}