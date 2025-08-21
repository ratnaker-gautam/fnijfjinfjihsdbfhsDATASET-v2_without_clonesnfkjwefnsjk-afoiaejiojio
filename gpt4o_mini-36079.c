//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define N 5  // Size of the maze

// Function to print the maze
void printMaze(int maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (maze[i][j] == 1)
                printf(" # ");
            else
                printf("   ");
        }
        printf("\n");
    }
}

// Function to check if (x, y) is a valid move
int isValidMove(int maze[N][N], int x, int y, int visited[N][N]) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 0 && !visited[x][y]);
}

// Recursive function to find the route using backtracking
int findPath(int maze[N][N], int x, int y, int visited[N][N]) {
    // Check if we've reached the goal
    if (x == N - 1 && y == N - 1) {
        visited[x][y] = 1;
        return 1;
    }

    // Check if the move is valid
    if (isValidMove(maze, x, y, visited)) {
        visited[x][y] = 1; // Mark the current cell as visited

        // Move down
        if (findPath(maze, x + 1, y, visited))
            return 1;

        // Move right
        if (findPath(maze, x, y + 1, visited))
            return 1;

        // Move up
        if (findPath(maze, x - 1, y, visited))
            return 1;

        // Move left
        if (findPath(maze, x, y - 1, visited))
            return 1;

        visited[x][y] = 0; // Backtrack
    }
    return 0; // No path found
}

int main() {
    // An intriguing maze where the great detective shall traverse
    int maze[N][N] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {1, 1, 1, 1, 0}
    };

    int visited[N][N] = {0}; // Tracks visited spaces

    printf("The Maze, a puzzle akin to one of my cases:\n");
    printMaze(maze);
    
    if (findPath(maze, 0, 0, visited)) {
        printf("\nThe path is found, my dear Watson!\n");
        
        // Print the path as found
        printf("Visited nodes:\n");
        for(int i = 0; i < N; i++) {
            for(int j = 0; j < N; j++) {
                if(visited[i][j])
                    printf(" (X) ");
                else
                    printf(" ( ) ");
            }
            printf("\n");
        }
    } else {
        printf("\nAlas! No path exists, we must investigate further.\n");
    }

    return 0;
}