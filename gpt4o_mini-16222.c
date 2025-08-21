//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define ROW 9
#define COL 10

// Define the structure to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// Create a structure to hold the minimum distance, previous cell and status
typedef struct {
    int dist[ROW][COL];
    int prev[ROW][COL];
    int visited[ROW][COL];
} PathfindingData;

// Function prototypes
void printSolution(PathfindingData data, Cell start, Cell end);
int isSafe(int grid[ROW][COL], int row, int col);
void dijkstra(int grid[ROW][COL], Cell start, Cell end);

int main() {
    // Create a sample grid
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 0, 0, 1, 1, 1, 0, 1},
        {0, 1, 1, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {1, 0, 0, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    Cell start = {0, 0}; // Starting point
    Cell end = {8, 9};   // Destination point

    dijkstra(grid, start, end);

    return 0;
}

// Function to print the shortest path
void printSolution(PathfindingData data, Cell start, Cell end) {
    if (data.dist[end.x][end.y] == INT_MAX) {
        printf("No path exists from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
        return;
    }
    
    printf("Shortest path distance: %d\n", data.dist[end.x][end.y]);
    printf("Path: ");
    
    int currentX = end.x;
    int currentY = end.y;
    while (!(currentX == start.x && currentY == start.y)) {
        printf("(%d, %d) ", currentX, currentY);
        int tempX = data.prev[currentX][currentY] / COL;
        int tempY = data.prev[currentX][currentY] % COL;
        currentX = tempX;
        currentY = tempY;
    }
    printf("(%d, %d)\n", start.x, start.y);
}

// Function to check if a cell is valid
int isSafe(int grid[ROW][COL], int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL) && (grid[row][col] == 0);
}

void dijkstra(int grid[ROW][COL], Cell start, Cell end) {
    PathfindingData data;
    
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            data.dist[i][j] = INT_MAX;
            data.prev[i][j] = -1;
            data.visited[i][j] = 0;
        }
    }

    data.dist[start.x][start.y] = 0;

    for (int count = 0; count < ROW * COL; count++) {
        int minDist = INT_MAX;
        int minRow = -1, minCol = -1;

        for (int r = 0; r < ROW; r++) {
            for (int c = 0; c < COL; c++) {
                if (!data.visited[r][c] && data.dist[r][c] < minDist) {
                    minDist = data.dist[r][c];
                    minRow = r;
                    minCol = c;
                }
            }
        }

        if (minRow == -1 || minCol == -1) {
            break; // No valid cell left
        }

        data.visited[minRow][minCol] = 1;

        // Explore neighbors
        for (int dr = -1; dr <= 1; dr++) {
            for (int dc = -1; dc <= 1; dc++) {
                if ((dr == 0 || dc == 0) && (dr != 0 || dc != 0)) { // No diagonal movement
                    int newRow = minRow + dr;
                    int newCol = minCol + dc;

                    if (isSafe(grid, newRow, newCol)) {
                        if (data.dist[minRow][minCol] + 1 < data.dist[newRow][newCol]) {
                            data.dist[newRow][newCol] = data.dist[minRow][minCol] + 1;
                            data.prev[newRow][newCol] = minRow * COL + minCol;
                        }
                    }
                }
            }
        }
    }

    printSolution(data, start, end);
}