//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// Struct to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// Struct to represent an A* Node
typedef struct {
    Cell cell;
    int f, g, h;
} Node;

// A function to check if a cell is valid
bool isValid(int row, int col) {
    return (row >= 0) && (col >= 0) && (row < ROW) && (col < COL);
}

// A function to check if the current cell is the destination
bool isDestination(int row, int col, Cell dest) {
    return row == dest.x && col == dest.y;
}

// A function to calculate the heuristic (Manhattan distance)
int calculateH(Cell src, Cell dest) {
    return abs(src.x - dest.x) + abs(src.y - dest.y);
}

// A function to implement A* pathfinding algorithm
void aStarPathfinding(char grid[ROW][COL], Cell src, Cell dest) {
    bool closedList[ROW][COL] = {false};
    Node openList[ROW * COL]; 
    int openListCount = 0;

    openList[openListCount++] = (Node){src, 0, 0, calculateH(src, dest)};
    
    while (openListCount > 0) {
        int minIndex = 0;
        for (int i = 1; i < openListCount; i++) {
            if (openList[i].f < openList[minIndex].f) {
                minIndex = i;
            }
        }

        Node currentNode = openList[minIndex];
        Cell currentCell = currentNode.cell;
        openList[minIndex] = openList[--openListCount];
        closedList[currentCell.x][currentCell.y] = true;

        if (isDestination(currentCell.x, currentCell.y, dest)) {
            printf("Path found to destination (%d, %d).\n", currentCell.x, currentCell.y);
            return;
        }

        int rowOffsets[] = {-1, 1, 0, 0};
        int colOffsets[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int newRow = currentCell.x + rowOffsets[i];
            int newCol = currentCell.y + colOffsets[i];

            if (isValid(newRow, newCol) && (grid[newRow][newCol] == '0') && !closedList[newRow][newCol]) {
                Node neighbor = { .cell = {newRow, newCol}, .g = currentNode.g + 1, .f = 0 };
                neighbor.h = calculateH(neighbor.cell, dest);
                neighbor.f = neighbor.g + neighbor.h;
                
                // Check if the neighbor is already in the open list
                bool inOpenList = false;
                for (int j = 0; j < openListCount; j++) {
                    if (openList[j].cell.x == neighbor.cell.x && openList[j].cell.y == neighbor.cell.y) {
                        inOpenList = true;
                        break;
                    }
                }

                if (!inOpenList) {
                    openList[openListCount++] = neighbor;
                }
            }
        }
    }

    printf("No path found to destination (%d, %d).\n", dest.x, dest.y);
}

// A simple function to print the grid
void printGrid(char grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    char grid[ROW][COL] = {
        {'0', '0', '0', '0', '0', '0', '1', '0', '0', '0'},
        {'0', '1', '1', '1', '0', '0', '0', '1', '1', '0'},
        {'0', '0', '0', '1', '0', '1', '1', '1', '0', '0'},
        {'0', '1', '0', '0', '0', '0', '0', '1', '0', '1'},
        {'0', '1', '1', '1', '1', '1', '0', '1', '0', '1'},
        {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
        {'1', '1', '1', '1', '1', '1', '1', '1', '1', '0'},
        {'0', '0', '0', '0', '0', '0', '0', '0', '0', '0'},
        {'0', '1', '1', '1', '1', '1', '1', '1', '1', '0'}
    };

    Cell source = {0, 0}; // Starting cell
    Cell destination = {8, 9}; // Destination cell

    printf("Grid representation:\n");
    printGrid(grid);
    printf("\nStarting A* Pathfinding...\n");
    aStarPathfinding(grid, source, destination);

    return 0;
}