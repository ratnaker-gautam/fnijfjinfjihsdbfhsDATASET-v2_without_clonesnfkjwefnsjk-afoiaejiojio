//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX 100
#define INF 999999

typedef struct {
    int row;
    int col;
} Node;

typedef struct {
    Node node;
    int gCost; // Cost from start to current node
    int hCost; // Heuristic cost to target node
    int fCost; // Total cost
} NodeDetails;

int grid[MAX][MAX];
bool visited[MAX][MAX];
NodeDetails nodeDetails[MAX][MAX];

int rows, cols;
Node start, goal;

int dx[] = {1, -1, 0, 0}; // Direction vectors for row movement
int dy[] = {0, 0, 1, -1}; // Direction vectors for column movement

int heuristic(Node a, Node b) {
    return abs(a.row - b.row) + abs(a.col - b.col); // Manhattan distance
}

bool isValid(int row, int col) {
    return (row >= 0) && (row < rows) && (col >= 0) && (col < cols) && (grid[row][col] == 0);
}

void initializeNodeDetails() {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            nodeDetails[i][j].gCost = INF;
            nodeDetails[i][j].hCost = 0;
            nodeDetails[i][j].fCost = INF;
            visited[i][j] = false;
        }
    }
}

void printPath(Node parent[MAX][MAX], Node current) {
    if (parent[current.row][current.col].row == -1 && parent[current.row][current.col].col == -1) {
        printf("Path: (%d, %d)", current.row, current.col);
        return;
    }
    printPath(parent, parent[current.row][current.col]);
    printf(" -> (%d, %d)", current.row, current.col);
}

void aStarPathfinding() {
    Node parent[MAX][MAX];
    initializeNodeDetails();
    
    nodeDetails[start.row][start.col].gCost = 0;
    nodeDetails[start.row][start.col].hCost = heuristic(start, goal);
    nodeDetails[start.row][start.col].fCost = nodeDetails[start.row][start.col].hCost;

    parent[start.row][start.col].row = -1;
    parent[start.row][start.col].col = -1;

    // Priority Queue using simple array for demonstration
    Node openList[MAX * MAX];
    int openCount = 0;

    openList[openCount++] = start;

    while (openCount > 0) {
        // Find node with minimum fCost
        int minIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (nodeDetails[openList[i].row][openList[i].col].fCost < nodeDetails[openList[minIndex].row][openList[minIndex].col].fCost) {
                minIndex = i;
            }
        }

        Node current = openList[minIndex];
        if (current.row == goal.row && current.col == goal.col) {
            printPath(parent, goal);
            printf("\n");
            return;
        }

        openCount--;
        openList[minIndex] = openList[openCount]; // Remove current node

        visited[current.row][current.col] = true;

        for (int i = 0; i < 4; i++) {
            int newRow = current.row + dx[i];
            int newCol = current.col + dy[i];

            if (isValid(newRow, newCol) && !visited[newRow][newCol]) {
                int gCost = nodeDetails[current.row][current.col].gCost + 1;
                if (gCost < nodeDetails[newRow][newCol].gCost) {
                    parent[newRow][newCol] = current;
                    nodeDetails[newRow][newCol].gCost = gCost;
                    nodeDetails[newRow][newCol].hCost = heuristic((Node){newRow, newCol}, goal);
                    nodeDetails[newRow][newCol].fCost = nodeDetails[newRow][newCol].gCost + nodeDetails[newRow][newCol].hCost;

                    // Add node to openList if not already present
                    bool exists = false;
                    for (int j = 0; j < openCount; j++) {
                        if (openList[j].row == newRow && openList[j].col == newCol) {
                            exists = true;
                            break;
                        }
                    }
                    if (!exists) {
                        openList[openCount++] = (Node){newRow, newCol};
                    }
                }
            }
        }
    }

    printf("No valid path found\n");
}

int main() {
    rows = 5; cols = 5;
    start = (Node){0, 0};
    goal = (Node){4, 4};

    // Example grid (0: free, 1: obstacle)
    int exampleGrid[5][5] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 0, 1, 0}
    };

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            grid[i][j] = exampleGrid[i][j];
        }
    }

    aStarPathfinding();

    return 0;
}