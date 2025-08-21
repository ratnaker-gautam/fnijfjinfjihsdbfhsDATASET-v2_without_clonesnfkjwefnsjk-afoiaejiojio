//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 5 // define the size of the maze

// Declare the maze
int maze[N][N] = {
    { 1, 0, 0, 1, 0 },
    { 1, 1, 0, 1, 1 },
    { 0, 1, 0, 0, 0 },
    { 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 1 }
};

// Prototype for the function to find the path
bool findPath(int x, int y, int solution[N][N]);

// Function to print the solution path
void printSolution(int solution[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf(" %d ", solution[i][j]);
        }
        printf("\n");
    }
}

// Check if the current position is valid
bool isValid(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

// Function to find the path 
bool findPath(int x, int y, int solution[N][N]) {
    // If (x,y) is the goal
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return true;
    }

    // Check if it is valid to visit (x,y)
    if (isValid(maze, x, y)) {
        solution[x][y] = 1; // mark as part of the solution

        // Move in the x-direction
        if (findPath(x + 1, y, solution)) return true;  
        
        // Move in the y-direction
        if (findPath(x, y + 1, solution)) return true;  

        // Backtrack if no path is found
        solution[x][y] = 0; // unmark the cell
        return false;
    }

    return false; // If not valid or no path found
}

// Main function
int main() {
    int solution[N][N] = { { 0 } }; // Initialize the solution matrix

    if (findPath(0, 0, solution)) { // Start from (0,0)
        printSolution(solution); // Print the solution path
    } else {
        printf("No path exists through the maze.\n");
    }

    return 0; // End of program
}