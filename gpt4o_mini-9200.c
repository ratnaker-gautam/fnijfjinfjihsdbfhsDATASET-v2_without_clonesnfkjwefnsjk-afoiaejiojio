//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 5
#define COL 5

// Directions for movement (Up, Down, Left, Right)
int rowDirection[] = { -1, 1, 0, 0 };
int colDirection[] = { 0, 0, -1, 1 };

// Function prototypes
void printSolution(int solution[ROW][COL]);
bool findPath(int maze[ROW][COL], int x, int y, int solution[ROW][COL]);

// Function to print the maze
void printMaze(int maze[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (maze[i][j] == 1) {
                printf("# ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

// Function to check if x and y are within the bounds and not a wall
bool isSafe(int maze[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 0);
}

// Function to find the path using DFS
bool findPath(int maze[ROW][COL], int x, int y, int solution[ROW][COL]) {
    // If (x, y) is the bottom-right corner, then we've found a solution
    if (x == ROW - 1 && y == COL - 1) {
        solution[x][y] = 1; // Mark this cell as part of the solution
        return true;
    }

    // Check if this cell is safe to proceed
    if (isSafe(maze, x, y)) {
        // Mark this cell as part of the solution path
        solution[x][y] = 1;

        // Move in all directions
        for (int dir = 0; dir < 4; dir++) {
            int nextX = x + rowDirection[dir];
            int nextY = y + colDirection[dir];

            // Recursively move to the next cell
            if (findPath(maze, nextX, nextY, solution)) {
                return true;
            }
        }

        // If none of the movements work out, then unmark this cell (backtrack)
        solution[x][y] = 0;
    }
    return false; // If no path found
}

// Function to print the solution path
void printSolution(int solution[ROW][COL]) {
    printf("The path found is:\n");
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (solution[i][j] == 1) {
                printf(" * ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main() {
    // 0 - path, 1 - wall
    int maze[ROW][COL] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {1, 1, 0, 1, 1},
        {0, 0, 0, 0, 0}
    };

    int solution[ROW][COL] = { {0} }; // Initialize the solution maze

    printf("Maze:\n");
    printMaze(maze);

    if (findPath(maze, 0, 0, solution) == false) {
        printf("No path found in the maze.\n");
    } else {
        printSolution(solution);
    }

    return 0;
}