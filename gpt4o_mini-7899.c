//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10
#define OBSTACLE -1
#define EMPTY 0
#define START 1
#define GOAL 2

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point parent;
    double f, g, h;
} Node;

Node grid[ROW][COL];
bool closedList[ROW][COL];
Point start, goal;

double heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool isValid(int row, int col) {
    return (row >= 0 && row < ROW && col >= 0 && col < COL && grid[row][col].f != OBSTACLE);
}

void addToClosedList(int row, int col) {
    closedList[row][col] = true;
}

bool isInClosedList(int row, int col) {
    return closedList[row][col];
}

void printPath(Point current) {
    while (current.x != start.x || current.y != start.y) {
        printf("Step to: (%d, %d)\n", current.x, current.y);
        current = grid[current.x][current.y].parent;
    }
    printf("Start at: (%d, %d)\n", start.x, start.y);
}

void astar() {
    int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    Node currentNode;
    
    grid[start.x][start.y].g = 0;
    grid[start.x][start.y].h = heuristic(start, goal);
    grid[start.x][start.y].f = grid[start.x][start.y].g + grid[start.x][start.y].h;
    currentNode.parent = start;

    while (true) {
        double lowest = 1e9;
        Point lowestPoint = {-1, -1};

        // Find the node with lowest f in the grid that is not in closedList
        for (int row = 0; row < ROW; row++) {
            for (int col = 0; col < COL; col++) {
                if (!isInClosedList(row, col) && grid[row][col].f < lowest) {
                    lowest = grid[row][col].f;
                    lowestPoint = (Point){row, col};
                }
            }
        }

        if (lowestPoint.x == -1) {
            printf("No solution found!\n");
            return; // No path found
        }

        if (lowestPoint.x == goal.x && lowestPoint.y == goal.y) {
            printf("Path found:\n");
            printPath(lowestPoint);
            return;
        }

        currentNode = grid[lowestPoint.x][lowestPoint.y];

        addToClosedList(lowestPoint.x, lowestPoint.y);

        // Explore neighbors
        for (int i = 0; i < 4; i++) {
            int newX = lowestPoint.x + directions[i][0];
            int newY = lowestPoint.y + directions[i][1];

            if (isValid(newX, newY) && !isInClosedList(newX, newY)) {
                double gNew = currentNode.g + 1;
                if (grid[newX][newY].g == 0 || gNew < grid[newX][newY].g) {
                    grid[newX][newY].g = gNew;
                    grid[newX][newY].h = heuristic((Point){newX, newY}, goal);
                    grid[newX][newY].f = grid[newX][newY].g + grid[newX][newY].h;
                    grid[newX][newY].parent = lowestPoint;
                }
            }
        }
    }
}

void initializeGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].f = EMPTY;
            grid[i][j].g = 0;
            grid[i][j].h = 0;
            closedList[i][j] = false;
        }
    }

    // Set obstacles
    grid[3][2].f = OBSTACLE;
    grid[3][3].f = OBSTACLE;
    grid[3][4].f = OBSTACLE;
    grid[4][4].f = OBSTACLE;
    grid[5][4].f = OBSTACLE;

    start.x = 0; start.y = 0; // Starting point
    goal.x = 7;  goal.y = 7;  // Goal point
}

int main() {
    initializeGrid();
    astar();
    return 0;
}