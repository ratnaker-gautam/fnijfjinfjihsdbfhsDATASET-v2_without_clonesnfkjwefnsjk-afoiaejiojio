//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define N 10 
#define M 10 

// Define directions for moving up, down, left, right
int rowMoves[] = { -1, 1, 0, 0 };
int colMoves[] = { 0, 0, -1, 1 };

// A structure to represent a cell in the grid
typedef struct {
    int x, y, distance;
} Node;

// Function prototypes
int isSafe(int grid[N][M], int visited[N][M], int row, int col);
void printPath(Node path[], int length);
void bfs(int grid[N][M], int startX, int startY, int endX, int endY);

// Main function
int main() {
    int grid[N][M] = {
        { 0, 0, 0, 0, 1, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 1, 1, 0, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 1, 0 },
        { 0, 1, 1, 1, 1, 1, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 1, 1, 0 },
        { 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 1, 1, 1, 1, 0 },
        { 0, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 1, 1, 1, 1, 1, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0 }
    };

    int startX = 0, startY = 0; // Starting point
    int endX = 9, endY = 9; // Ending point

    bfs(grid, startX, startY, endX, endY);

    return 0;
}

// Check if a cell is safe to visit
int isSafe(int grid[N][M], int visited[N][M], int row, int col) {
    return (row >= 0 && row < N && col >= 0 && col < M && 
            grid[row][col] == 0 && visited[row][col] == 0);
}

// Print the path taken
void printPath(Node path[], int length) {
    printf("Path taken:\n");
    for (int i = 0; i < length; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

// BFS algorithm for pathfinding
void bfs(int grid[N][M], int startX, int startY, int endX, int endY) {
    int visited[N][M] = { {0} };
    Node queue[N * M];
    Node path[N * M];
    int front = -1, rear = -1;

    // Initial position
    queue[++rear] = (Node){startX, startY, 0};
    visited[startX][startY] = 1;
    int pathLength = 0;

    while (front < rear) {
        Node current = queue[++front];

        // If reached the destination
        if (current.x == endX && current.y == endY) {
            path[pathLength++] = current;
            printPath(path, pathLength);
            return;
        }

        // Explore adjacent cells
        for (int i = 0; i < 4; i++) {
            int newX = current.x + rowMoves[i];
            int newY = current.y + colMoves[i];

            if (isSafe(grid, visited, newX, newY)) {
                visited[newX][newY] = 1;
                queue[++rear] = (Node){newX, newY, current.distance + 1};
                path[pathLength++] = current; // Store the path
            }
        }
    }

    printf("No path found.\n");
}