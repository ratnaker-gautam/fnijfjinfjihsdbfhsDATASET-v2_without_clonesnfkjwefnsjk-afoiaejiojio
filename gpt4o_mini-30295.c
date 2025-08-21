//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROW 5
#define COL 5

// A structure to hold the properties of a point in the grid
typedef struct {
    int x;
    int y;
} Point;

// A structure to represent a cell in the grid
typedef struct {
    bool walkable; // Whether the cell is walkable
    int cost; // Cost to move to this cell
} Cell;

// A structure to represent the pathfinding algorithm
typedef struct {
    Cell grid[ROW][COL]; // The grid of cells
    Point parent[ROW][COL]; // To trace the path
    int gCost[ROW][COL]; // Cost from start to cell
    int hCost[ROW][COL]; // Heuristic cost from cell to goal
} PathFinder;

void initGrid(PathFinder *pf) {
    // Initialize the grid with walkable and non-walkable cells
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            pf->grid[i][j].walkable = true; // By default, all cells are walkable
            pf->grid[i][j].cost = 1; // Cost to move onto each cell is 1
        }
    }

    // Set some cells as non-walkable (walls)
    pf->grid[1][1].walkable = false;
    pf->grid[1][2].walkable = false;
    pf->grid[2][1].walkable = false;
}

void printGrid(PathFinder *pf) {
    printf("Grid:\n");
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (pf->grid[i][j].walkable) {
                printf(". ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

int getHCost(Point a, Point b) {
    // Heuristic cost using Manhattan Distance
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool isValid(int row, int col) {
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

void pathfind(PathFinder *pf, Point start, Point goal) {
    bool visited[ROW][COL] = { false }; // to track visited cells
    pf->parent[start.x][start.y] = (Point){-1, -1}; // Start point has no parent
    pf->gCost[start.x][start.y] = 0; // Cost to start is 0
    pf->hCost[start.x][start.y] = getHCost(start, goal); // Heuristic cost from start to goal
    
    // Using a simple queue-like approach to store the cells
    Point queue[ROW * COL];
    int front = 0, rear = 0;
    queue[rear++] = start;

    while (front < rear) {
        Point current = queue[front++]; // Dequeue cell

        if (current.x == goal.x && current.y == goal.y) {
            printf("Path found!\n");
            // Reconstruct path from the goal to start
            Point temp = goal;
            while (temp.x != -1 && temp.y != -1) {
                printf("(%d, %d) ", temp.x, temp.y);
                temp = pf->parent[temp.x][temp.y];
            }
            printf("\n");
            return;
        }

        visited[current.x][current.y] = true;

        // Check all adjacent cells (up, down, left, right)
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx == 0 && dy == 0) || (dx != 0 && dy != 0)) continue; // skip diagonal moves
                int newRow = current.x + dx;
                int newCol = current.y + dy;

                if (isValid(newRow, newCol) && pf->grid[newRow][newCol].walkable && !visited[newRow][newCol]) {
                    // Calculate costs
                    int newGCost = pf->gCost[current.x][current.y] + pf->grid[newRow][newCol].cost;
                    if (pf->gCost[newRow][newCol] == 0 || newGCost < pf->gCost[newRow][newCol]) {
                        pf->gCost[newRow][newCol] = newGCost;
                        pf->hCost[newRow][newCol] = getHCost((Point){newRow, newCol}, goal);
                        pf->parent[newRow][newCol] = current; // Set parent
                        queue[rear++] = (Point){newRow, newCol}; // Enqueue new cell
                    }
                }
            }
        }
    }

    printf("No path found.\n");
}

int main() {
    PathFinder pf;
    initGrid(&pf);
    Point start = {0, 0}; // Starting point
    Point goal = {4, 4}; // Goal point

    printGrid(&pf);
    pathfind(&pf, start, goal);

    return 0;
}