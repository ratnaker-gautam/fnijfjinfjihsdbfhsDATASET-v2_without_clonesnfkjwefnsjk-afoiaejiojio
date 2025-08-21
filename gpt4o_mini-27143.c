//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: safe
#include <stdio.h>
#include <stdbool.h>

#define N 5  // Dimensions of the maze
#define PATH '1'
#define WALL '0'

// Function prototypes
void printMaze(char maze[N][N]);
bool isSafe(char maze[N][N], int visited[N][N], int x, int y);
bool findPath(char maze[N][N], int visited[N][N], int x, int y, int destX, int destY);
void initializeVisited(int visited[N][N]);

int main() {
    // Define the maze - 1 for path, 0 for wall
    char maze[N][N] = {
        { PATH, WALL, WALL, PATH, PATH },
        { PATH, WALL, WALL, WALL, PATH },
        { PATH, PATH, PATH, WALL, PATH },
        { WALL, WALL, PATH, WALL, WALL },
        { PATH, PATH, PATH, PATH, PATH }
    };
    
    int visited[N][N];
    initializeVisited(visited);
    
    printf("Maze:\n");
    printMaze(maze);
    
    int startX = 0, startY = 0; // Starting point
    int destX = 4, destY = 4;   // Destination point
    
    if (findPath(maze, visited, startX, startY, destX, destY)) {
        printf("A path exists from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    } else {
        printf("No path exists from (%d, %d) to (%d, %d)\n", startX, startY, destX, destY);
    }
    
    return 0;
}

// Function to print the maze
void printMaze(char maze[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if it's safe to move to (x, y)
bool isSafe(char maze[N][N], int visited[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && 
            maze[x][y] == PATH && !visited[x][y]);
}

// DFS function to find a path from (x, y) to (destX, destY)
bool findPath(char maze[N][N], int visited[N][N], int x, int y, int destX, int destY) {
    // If we reach the destination
    if (x == destX && y == destY) {
        return true;
    }

    // Check if it's safe to move to (x, y)
    if (isSafe(maze, visited, x, y)) {
        // Mark the cell as visited
        visited[x][y] = 1;

        // Move in each possible direction: down, up, right, left
        if (findPath(maze, visited, x + 1, y, destX, destY) ||  // Down
            findPath(maze, visited, x - 1, y, destX, destY) ||  // Up
            findPath(maze, visited, x, y + 1, destX, destY) ||  // Right
            findPath(maze, visited, x, y - 1, destX, destY)) {  // Left
            return true;
        }

        // Backtrack: unmark this cell as visited
        visited[x][y] = 0;
    }
    return false; // No path found
}

// Function to initialize visited array
void initializeVisited(int visited[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            visited[i][j] = 0; // Mark all cells as unvisited
        }
    }
}