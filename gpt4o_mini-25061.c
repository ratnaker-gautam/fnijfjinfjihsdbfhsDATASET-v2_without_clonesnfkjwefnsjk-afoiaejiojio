//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX 20
#define WALL -1
#define EMPTY 0
#define START 1
#define GOAL 2
#define PATH 3

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent;
    int f, g, h;
    bool open;
} Node;

Node grid[MAX][MAX];
Point start, goal;

void initializeGrid() {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            grid[i][j].open = false;
            grid[i][j].g = 0;
            grid[i][j].h = 0;
            grid[i][j].f = 0;
            grid[i][j].parent.x = -1;
            grid[i][j].parent.y = -1;
        }
    }
}

void printGrid() {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (grid[i][j].open) {
                printf(" . ");
            } else if (grid[i][j].f == WALL) {
                printf(" # ");
            } else if (grid[i][j].f == START) {
                printf(" S ");
            } else if (grid[i][j].f == GOAL) {
                printf(" G ");
            } else if (grid[i][j].f == PATH) {
                printf(" * ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

bool validMove(int x, int y) {
    return (x >= 0 && x < MAX && y >= 0 && y < MAX && grid[x][y].f != WALL);
}

void aStar() {
    int openSet[MAX * MAX];
    int openCount = 0;

    grid[start.x][start.y].g = 0;
    grid[start.x][start.y].h = heuristic(start, goal);
    grid[start.x][start.y].f = grid[start.x][start.y].g + grid[start.x][start.y].h;
    grid[start.x][start.y].open = true;

    openSet[openCount++] = start.x * MAX + start.y;

    while (openCount > 0) {
        int minIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (grid[openSet[i] / MAX][openSet[i] % MAX].f < grid[openSet[minIndex] / MAX][openSet[minIndex] % MAX].f) {
                minIndex = i;
            }
        }

        Point current = {openSet[minIndex] / MAX, openSet[minIndex] % MAX};

        if (current.x == goal.x && current.y == goal.y) {
            // Reconstruct path
            while (current.x != start.x || current.y != start.y) {
                grid[current.x][current.y].f = PATH;
                current = grid[current.x][current.y].parent;
            }
            grid[start.x][start.y].f = START;
            return;
        }

        // Remove current from open set
        for (int i = minIndex; i < openCount - 1; i++) {
            openSet[i] = openSet[i + 1];
        }
        openCount--;

        // Neighbors
        int directions[4][2] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
        for (int i = 0; i < 4; i++) {
            int x = current.x + directions[i][0];
            int y = current.y + directions[i][1];

            if (validMove(x, y)) {
                int tentativeG = grid[current.x][current.y].g + 1;

                if (!grid[x][y].open || tentativeG < grid[x][y].g) {
                    grid[x][y].parent = current;
                    grid[x][y].g = tentativeG;
                    grid[x][y].h = heuristic((Point){x, y}, goal);
                    grid[x][y].f = grid[x][y].g + grid[x][y].h;
                    grid[x][y].open = true;

                    // Add to open set if not already present
                    bool inOpenSet = false;
                    for (int j = 0; j < openCount; j++) {
                        if (openSet[j] == x * MAX + y) {
                            inOpenSet = true;
                            break;
                        }
                    }
                    if (!inOpenSet) {
                        openSet[openCount++] = x * MAX + y;
                    }
                }
            }
        }
    }
}

int main() {
    printf("Welcome to the A* Pathfinding Algorithm Visualizer!\n\n");
    initializeGrid();

    // Set up the grid
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            grid[i][j].f = EMPTY; // Set all to empty
        }
    }

    // Define start and goal
    start = (Point){0, 0};
    goal = (Point){MAX - 1, MAX - 1};
    grid[start.x][start.y].f = START;
    grid[goal.x][goal.y].f = GOAL;

    // Create random walls
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (rand() % 10 < 3 && (i != 0 || j != 0) && (i != MAX - 1 || j != MAX - 1)) {
                grid[i][j].f = WALL;
            }
        }
    }

    printf("Here's your grid:\n");
    printGrid();

    printf("\nStarting the A* Pathfinding...\n");
    aStar();

    printf("\nHere's the final grid with the path found:\n");
    printGrid();

    return 0;
}