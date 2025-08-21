//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ROW 10
#define COL 10

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node parent;
    int g, h, f;
    bool blocked;
} Cell;

Cell grid[ROW][COL];
Node start, goal;

// Heuristic function (Manhattan distance)
int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

// To check if a cell is valid for movement
bool isValid(int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && !grid[x][y].blocked);
}

// A* Pathfinding algorithm
void aStarPathfinding() {
    bool closedList[ROW][COL] = {false};
    Cell* openList = malloc(ROW * COL * sizeof(Cell));
    int openListSize = 0;
    
    // Start with the initial node
    grid[start.x][start.y].g = 0;
    grid[start.x][start.y].h = heuristic(start, goal);
    grid[start.x][start.y].f = grid[start.x][start.y].g + grid[start.x][start.y].h;

    openList[openListSize++] = grid[start.x][start.y];

    while (openListSize > 0) {
        // Find the node with the least f in the open list
        int index = -1, lowestF = INT_MAX;
        for (int i = 0; i < openListSize; i++) {
            if (openList[i].f < lowestF) {
                lowestF = openList[i].f;
                index = i;
            }
        }

        Node current = openList[index].parent;
        if (current.x == goal.x && current.y == goal.y) {
            printf("Path found!\n");
            return;
        }

        // Remove current from openList and add it to closedList
        for (int i = index; i < openListSize - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openListSize--;
        closedList[current.x][current.y] = true;

        // Check all 4 possible neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx == 0 || dy == 0) && (dx != dy)) { // Not diagonal
                    int neighborX = current.x + dx;
                    int neighborY = current.y + dy;

                    if (isValid(neighborX, neighborY) && !closedList[neighborX][neighborY]) {
                        int gTemp = grid[current.x][current.y].g + 1;
                        if (gTemp < grid[neighborX][neighborY].g || grid[neighborX][neighborY].g == 0) {
                            grid[neighborX][neighborY].g = gTemp;
                            grid[neighborX][neighborY].h = heuristic((Node){neighborX, neighborY}, goal);
                            grid[neighborX][neighborY].f = grid[neighborX][neighborY].g + grid[neighborX][neighborY].h;
                            grid[neighborX][neighborY].parent = current;

                            // Add neighbor to openList if not already present
                            bool inOpenList = false;
                            for (int i = 0; i < openListSize; i++) {
                                if (openList[i].parent.x == neighborX && openList[i].parent.y == neighborY) {
                                    inOpenList = true;
                                    break;
                                }
                            }
                            if (!inOpenList) {
                                openList[openListSize++] = grid[neighborX][neighborY];
                            }
                        }
                    }
                }
            }
        }
    }

    printf("No Path Found!\n");
    free(openList);
}

void initializeGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].blocked = false;
            grid[i][j].g = 0;
            grid[i][j].h = 0;
            grid[i][j].f = 0;
            grid[i][j].parent = (Node){-1, -1}; // No parent initially
        }
    }

    // Example of setting obstacles
    grid[1][2].blocked = true;
    grid[1][3].blocked = true;
    grid[1][4].blocked = true;
}

int main() {
    start = (Node){0, 0};
    goal = (Node){7, 7};

    initializeGrid();
    aStarPathfinding();

    return 0;
}