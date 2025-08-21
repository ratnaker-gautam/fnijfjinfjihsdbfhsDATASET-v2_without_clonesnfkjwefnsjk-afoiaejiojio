//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 5

// Define the maze
int maze[N][M] = {
    { 0, 1, 0, 0, 0 },
    { 0, 1, 1, 1, 0 },
    { 0, 0, 0, 1, 0 },
    { 0, 1, 0, 0, 0 },
    { 0, 0, 0, 1, 0 }
};

// Mark the solution path
int solution[N][M];

// Function declarations
void printMaze();
void printSolution();
int findPath(int x, int y);

// Main function
int main() {
    printf("Welcome to the Maze Route Finder!\n");
    printMaze();
    if (findPath(0, 0)) {
        printf("\nPath found!\n");
        printSolution();
    } else {
        printf("\nNo path exists from the start to the end!\n");
    }
    return 0;
}

// Function to print the maze
void printMaze() {
    printf("Maze representation (0 = path, 1 = wall):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to print the solution
void printSolution() {
    printf("Solution path (denoted by '*' characters):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (solution[i][j]) {
                printf("* ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

// Function to find the path recursively
int findPath(int x, int y) {
    // Check if we are out of bounds
    if (x < 0 || x >= N || y < 0 || y >= M) {
        return 0;
    }
    
    // Check if we hit a wall or have already visited this cell
    if (maze[x][y] == 1 || solution[x][y] == 1) {
        return 0;
    }

    // Mark this cell as part of the solution path
    solution[x][y] = 1;

    // Check if we've reached the destination
    if (x == N - 1 && y == M - 1) {
        return 1;
    }

    // Move in all possible directions (down, up, right, left)
    if (findPath(x + 1, y) || findPath(x - 1, y) ||
        findPath(x, y + 1) || findPath(x, y - 1)) {
        return 1;
    }

    // Unmark this cell if the path does not lead to a solution
    solution[x][y] = 0;
    
    return 0;
}