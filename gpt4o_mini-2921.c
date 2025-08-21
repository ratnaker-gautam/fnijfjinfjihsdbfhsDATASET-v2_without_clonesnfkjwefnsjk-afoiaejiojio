//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 9
#define COL 10

// A structure to represent a cell in the grid
typedef struct {
    int x, y;
} Cell;

// A structure to represent a node in the grid
typedef struct {
    Cell parent;  // Parent Cell
    float f, g, h;  // f is the total cost, g is the cost from start to current cell, and h is the heuristic cost to the destination
} Node;

// Structure to hold the grid layout and costs
typedef struct {
    int grid[ROW][COL];
    Node nodes[ROW][COL];
    bool closedList[ROW][COL];
} Pathfinding;

// Function prototypes
void initializePathfinding(Pathfinding *pf);
void printGrid(const Pathfinding *pf);
void findPath(Pathfinding *pf, Cell start, Cell dest);
float heuristic(Cell a, Cell b);
void resetClosedList(Pathfinding *pf);
void addCellToClosedList(Pathfinding *pf, Cell cell);
bool isCellInClosedList(const Pathfinding *pf, Cell cell);

int main() {
    Pathfinding pf;
    initializePathfinding(&pf);

    // Define the start and end points
    Cell start = {0, 0};
    Cell dest = {8, 9};

    printf("Grid Layout (0 = open, 1 = blocked):\n");
    printGrid(&pf);

    // Perform pathfinding
    findPath(&pf, start, dest);

    return 0;
}

void initializePathfinding(Pathfinding *pf) {
    // Initial grid setup: 0 = walkable, 1 = non-walkable
    int tempGrid[ROW][COL] = {
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 1, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
        {0, 0, 0, 1, 1, 1, 0, 1, 1, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Populate the grid and initialize nodes
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            pf->grid[i][j] = tempGrid[i][j];
            pf->nodes[i][j].parent = (Cell){-1, -1};
            pf->nodes[i][j].f = pf->nodes[i][j].g = pf->nodes[i][j].h = UINT_MAX;
            pf->closedList[i][j] = false;
        }
    }
}

void printGrid(const Pathfinding *pf) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", pf->grid[i][j]);
        }
        printf("\n");
    }
}

void findPath(Pathfinding *pf, Cell start, Cell dest) {
    pf->nodes[start.x][start.y].g = 0;
    pf->nodes[start.x][start.y].h = heuristic(start, dest);
    pf->nodes[start.x][start.y].f = pf->nodes[start.x][start.y].g + pf->nodes[start.x][start.y].h;

    Cell openList[ROW * COL];
    int openListSize = 0;
    
    openList[openListSize++] = start;

    while (openListSize > 0) {
        // Find the cell with the lowest f in the open list
        Cell current = openList[0];
        int currentIndex = 0;

        for (int i = 1; i < openListSize; i++) {
            if (pf->nodes[openList[i].x][openList[i].y].f < pf->nodes[current.x][current.y].f) {
                current = openList[i];
                currentIndex = i;
            }
        }

        // If we are at the destination, reconstruct the path
        if (current.x == dest.x && current.y == dest.y) {
            printf("Path found:\n");
            Cell pathCell = current;
            while (pathCell.x != -1 && pathCell.y != -1) {
                printf("(%d, %d) ", pathCell.x, pathCell.y);
                pathCell = pf->nodes[pathCell.x][pathCell.y].parent;
            }
            printf("\n");
            return;
        }

        // Remove current from open list
        openList[currentIndex] = openList[--openListSize];
        
        // Add current to closed list
        addCellToClosedList(pf, current);

        // Possible 8 directions to explore
        int dRow[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dCol[] = {-1, 0, 1, -1, 1, -1, 0, 1};

        for (int i = 0; i < 8; i++) {
            int newRow = current.x + dRow[i];
            int newCol = current.y + dCol[i];

            if (newRow >= 0 && newRow < ROW && newCol >= 0 && newCol < COL && 
                pf->grid[newRow][newCol] == 0 && !isCellInClosedList(pf, (Cell){newRow, newCol})) {
                
                float gNew = pf->nodes[current.x][current.y].g + 1; // Assuming uniform cost
                if (gNew < pf->nodes[newRow][newCol].g) {
                    pf->nodes[newRow][newCol].g = gNew;
                    pf->nodes[newRow][newCol].h = heuristic((Cell){newRow, newCol}, dest);
                    pf->nodes[newRow][newCol].f = pf->nodes[newRow][newCol].g + pf->nodes[newRow][newCol].h;
                    pf->nodes[newRow][newCol].parent = current;

                    // Add to open list if it's not already there
                    bool alreadyInOpenList = false;
                    for (int j = 0; j < openListSize; j++) {
                        if (openList[j].x == newRow && openList[j].y == newCol) {
                            alreadyInOpenList = true;
                            break;
                        }
                    }
                    if (!alreadyInOpenList) {
                        openList[openListSize++] = (Cell){newRow, newCol};
                    }
                }
            }
        }
    }
    printf("Path not found.\n");
}

float heuristic(Cell a, Cell b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addCellToClosedList(Pathfinding *pf, Cell cell) {
    pf->closedList[cell.x][cell.y] = true;
}

bool isCellInClosedList(const Pathfinding *pf, Cell cell) {
    return pf->closedList[cell.x][cell.y];
}