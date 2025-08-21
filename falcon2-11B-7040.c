//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to find the maze route
void findMazeRoute(int maze[][20], int width, int height, int startRow, int startCol, int endRow, int endCol) {
    int visited[20][20];
    bool found = false;

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            visited[i][j] = false;
        }
    }

    // Mark the start and end positions as visited
    visited[startRow][startCol] = true;
    visited[endRow][endCol] = true;

    // Create a queue for BFS
    int queue[100];
    int front = 0;
    int rear = 0;

    // Enqueue the start position
    queue[rear++] = startRow;
    queue[rear++] = startCol;

    // Perform BFS
    while (front < rear) {
        // Dequeue a position
        int currentRow = queue[front++];
        int currentCol = queue[front++];

        // Check if the current position is the end position
        if (currentRow == endRow && currentCol == endCol) {
            found = true;
            break;
        }

        // Explore all adjacent positions
        int numAdjacent = 0;

        for (int i = 0; i < 4; i++) {
            int newRow = currentRow + maze[currentRow][currentCol];
            int newCol = currentCol + maze[currentRow][currentCol];

            // Check if the adjacent position is within the maze and not visited
            if (newRow >= 0 && newRow < height && newCol >= 0 && newCol < width &&!visited[newRow][newCol]) {
                visited[newRow][newCol] = true;
                queue[rear++] = newRow;
                queue[rear++] = newCol;
                numAdjacent++;
            }
        }

        // If no adjacent positions are found, backtrack
        if (numAdjacent == 0) {
            visited[currentRow][currentCol] = false;
            queue[front--] = currentRow;
            queue[front--] = currentCol;
        }
    }

    // If the route was not found, print an error message
    if (!found) {
        printf("Error: Maze route not found\n");
    }
}

int main() {
    int maze[20][20] = {
        {0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 0, 1, 1},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
    };

    int width = 5;
    int height = 5;
    int startRow = 0;
    int startCol = 0;
    int endRow = 4;
    int endCol = 4;

    findMazeRoute(maze, width, height, startRow, startCol, endRow, endCol);

    return 0;
}