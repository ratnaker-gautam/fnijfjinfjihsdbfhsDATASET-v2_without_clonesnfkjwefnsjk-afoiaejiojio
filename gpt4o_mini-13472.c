//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10

typedef struct { int x, y; } Node;

// Create a structure for the A* node
typedef struct {
    Node parent; 
    double f;    
    double g;    
    double h;    
} AStarNode;

// Function declarations
double calculateH(Node a, Node b);
bool isValid(int row, int col);
bool isDestination(Node pos, Node dest);
bool isUnblocked(int grid[ROW][COL], Node pos);
void tracePath(AStarNode aStarNodes[ROW][COL], Node dest);
void aStarSearch(int grid[ROW][COL], Node start, Node dest);

int main() {
    int grid[ROW][COL] = {
        {0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 1, 1, 1, 1, 0},
        {0, 1, 0, 1, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 1, 1, 0, 0},
        {0, 1, 1, 1, 1, 0, 0, 0, 0, 0}
    };

    Node start = {0, 0}; // Starting position
    Node dest = {9, 9};  // Destination position

    aStarSearch(grid, start, dest);
    
    return 0;
}

// Calculate the heuristic (Manhattan distance)
double calculateH(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

// Check if the cell is valid (inside the grid boundaries)
bool isValid(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL);
}

// Check if we've reached the destination
bool isDestination(Node pos, Node dest) {
    return pos.x == dest.x && pos.y == dest.y;
}

// Check if the specified cell is unblocked
bool isUnblocked(int grid[ROW][COL], Node pos) {
    return (grid[pos.x][pos.y] == 0);
}

// Trace the path
void tracePath(AStarNode aStarNodes[ROW][COL], Node dest) {
    printf("Path to destination: \n");
    Node curr = dest;
    while (aStarNodes[curr.x][curr.y].parent.x != -1 && aStarNodes[curr.x][curr.y].parent.y != -1) {
        printf("-> (%d, %d) ", curr.x, curr.y);
        curr = aStarNodes[curr.x][curr.y].parent;
    }
    printf("-> (%d, %d)\n", curr.x, curr.y); // Starting node
}

// A* search algorithm
void aStarSearch(int grid[ROW][COL], Node start, Node dest) {
    if (!isValid(start.x, start.y) || !isValid(dest.x, dest.y)) {
        printf("Invalid start or destination point!\n");
        return;
    }
    
    if (!isUnblocked(grid, start) || !isUnblocked(grid, dest)) {
        printf("Start or destination is blocked!\n");
        return;
    }

    bool closedList[ROW][COL] = { false };
    
    AStarNode aStarNodes[ROW][COL];
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++) 
            aStarNodes[i][j] = (AStarNode){.parent = {-1, -1}, .f = 0, .g = 0, .h = 0};

    int openList[ROW * COL][2]; // Holds list of nodes to be evaluated
    int openCount = 0;

    openList[openCount][0] = start.x;
    openList[openCount][1] = start.y;
    openCount++;

    aStarNodes[start.x][start.y].g = 0;
    aStarNodes[start.x][start.y].h = calculateH(start, dest);
    aStarNodes[start.x][start.y].f = aStarNodes[start.x][start.y].g + aStarNodes[start.x][start.y].h;

    while (openCount > 0) {
        int minIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (aStarNodes[openList[i][0]][openList[i][1]].f < aStarNodes[openList[minIndex][0]][openList[minIndex][1]].f) {
                minIndex = i;
            }
        }

        Node curr = {openList[minIndex][0], openList[minIndex][1]};
        
        if (isDestination(curr, dest)) {
            tracePath(aStarNodes, dest);
            return;
        }

        openList[minIndex][0] = openList[openCount - 1][0];
        openList[minIndex][1] = openList[openCount - 1][1];
        openCount--;
        closedList[curr.x][curr.y] = true;

        for (int newX = -1; newX <= 1; newX++) {
            for (int newY = -1; newY <= 1; newY++) {
                Node neighbour = {curr.x + newX, curr.y + newY};
                if (isValid(neighbour.x, neighbour.y) && (newX != 0 || newY != 0) && 
                    isUnblocked(grid, neighbour) && !closedList[neighbour.x][neighbour.y]) {

                    double gNew = aStarNodes[curr.x][curr.y].g + ((newX != 0 && newY != 0) ? 1.4 : 1.0);
                    double hNew = calculateH(neighbour, dest);
                    double fNew = gNew + hNew;

                    if (aStarNodes[neighbour.x][neighbour.y].f == 0 || aStarNodes[neighbour.x][neighbour.y].f > fNew) {
                        aStarNodes[neighbour.x][neighbour.y].g = gNew;
                        aStarNodes[neighbour.x][neighbour.y].h = hNew;
                        aStarNodes[neighbour.x][neighbour.y].f = fNew;
                        aStarNodes[neighbour.x][neighbour.y].parent = curr;

                        // Add to open list if not present
                        bool foundInOpen = false;
                        for (int i = 0; i < openCount; i++) {
                            if (openList[i][0] == neighbour.x && openList[i][1] == neighbour.y) {
                                foundInOpen = true;
                                break;
                            }
                        }
                        if (!foundInOpen) {
                            openList[openCount][0] = neighbour.x;
                            openList[openCount][1] = neighbour.y;
                            openCount++;
                        }
                    }
                }
            }
        }
    }

    printf("No path found!\n");
}