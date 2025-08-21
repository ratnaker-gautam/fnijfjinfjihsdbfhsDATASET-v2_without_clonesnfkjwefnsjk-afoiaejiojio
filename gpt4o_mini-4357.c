//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 5
#define COL 5

// Struct to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// Function to check if a cell is valid
bool isValid(int grid[ROW][COL], bool visited[ROW][COL], int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && 
           (grid[row][col] == 0 && !visited[row][col]);
}

// Function to find the shortest path using Dijkstra's algorithm
void dijkstra(int grid[ROW][COL], Cell start, Cell dest) {
    int dist[ROW][COL];
    bool visited[ROW][COL];
    int prev[ROW][COL];
    
    // Initialize distances and visited arrays
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            dist[i][j] = INT_MAX;
            visited[i][j] = false;
            prev[i][j] = -1;
        }
    }

    dist[start.x][start.y] = 0;

    // Dijkstra's algorithm loop
    for (int count = 0; count < ROW * COL; count++) {
        int minDist = INT_MAX;
        Cell minCell;

        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (!visited[i][j] && dist[i][j] < minDist) {
                    minDist = dist[i][j];
                    minCell.x = i;
                    minCell.y = j;
                }
            }
        }

        visited[minCell.x][minCell.y] = true;

        // Traverse the neighbors
        int rowNum[] = { -1, 1, 0, 0 };
        int colNum[] = { 0, 0, -1, 1 };

        for (int i = 0; i < 4; i++) {
            int newRow = minCell.x + rowNum[i];
            int newCol = minCell.y + colNum[i];

            if (isValid(grid, visited, newRow, newCol)) {
                if (dist[minCell.x][minCell.y] + 1 < dist[newRow][newCol]) {
                    dist[newRow][newCol] = dist[minCell.x][minCell.y] + 1;
                    prev[newRow][newCol] = minCell.x * COL + minCell.y; // Store the previous cell
                }
            }
        }
    }

    // Backtrack to find the path
    int path[ROW * COL];
    int path_index = 0;
    int currentCell = dest.x * COL + dest.y;

    while (currentCell != -1) {
        path[path_index++] = currentCell;
        currentCell = prev[currentCell / COL][currentCell % COL];
    }

    // Print the path in reverse order
    printf("Shortest path from (%d, %d) to (%d, %d):\n", start.x, start.y, dest.x, dest.y);
    for (int i = path_index - 1; i >= 0; i--) {
        int r = path[i] / COL;
        int c = path[i] % COL;
        printf("(%d, %d) ", r, c);
    }
    printf("\n");
}

int main() {
    // 0 represents free space and 1 represents an obstacle
    int grid[ROW][COL] = {
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 1},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };

    Cell start = {0, 0}; // Starting point
    Cell dest = {4, 4};  // Destination point

    dijkstra(grid, start, dest);

    return 0;
}