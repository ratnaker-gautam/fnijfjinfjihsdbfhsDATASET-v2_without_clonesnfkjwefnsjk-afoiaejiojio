//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX 10

void printMaze(int maze[MAX][MAX], int n);
bool findRoute(int maze[MAX][MAX], int x, int y, int n, int solution[MAX][MAX]);

// Function to print the maze
void printMaze(int maze[MAX][MAX], int n) {
    printf("The current state of the maze is:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (maze[i][j] == 1) {
                printf(" █ "); // Representing walls with blocks
            } else if (maze[i][j] == 2) {
                printf(" · "); // Representing the path taken
            } else {
                printf("   "); // Empty cell
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Utility function to check if x, y is valid index
bool isSafe(int maze[MAX][MAX], int x, int y, int n) {
    return (x >= 0 && x < n && y >= 0 && y < n && maze[x][y] == 0);
}

// Recursive function to find the route through the maze
bool findRoute(int maze[MAX][MAX], int x, int y, int n, int solution[MAX][MAX]) {
    // Base case: if (x,y is goal position)
    if (x == n - 1 && y == n - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if it's safe to move to this cell
    if (isSafe(maze, x, y, n)) {
        // Mark x, y as part of solution path
        solution[x][y] = 1;

        // Move forward in x direction
        if (findRoute(maze, x + 1, y, n, solution))
            return true;

        // If moving in x direction doesn't give a solution
        // then move down in y direction
        if (findRoute(maze, x, y + 1, n, solution))
            return true;

        // If none of the above movements work then
        // BACKTRACK: unmark x, y as part of solution path
        solution[x][y] = 0;
        return false;
    }
    return false;
}

// Main function
int main() {
    int maze[MAX][MAX] = {
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 0, 1, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0}
    };

    int solution[MAX][MAX] = {0};
    int n = 10;

    // Print the initial maze
    printf("Welcome to the Maze Route Finder!\n");
    printMaze(maze, n);

    // Find the route through the maze
    if (findRoute(maze, 0, 0, n, solution)) {
        printf("A route has been found through the maze:\n");
        printMaze(solution, n);
    } else {
        printf("No route has been found!\n");
    }

    return 0;
}