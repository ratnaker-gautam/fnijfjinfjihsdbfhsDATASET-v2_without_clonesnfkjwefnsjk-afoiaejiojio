//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define ROW 10
#define COL 10
#define MAX 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point parent; // Parent cell
    float gCost;  // Cost from start to current cell
    float hCost;  // Heuristic cost from current cell to end
    float fCost;  // Total cost
} Node;

char grid[ROW][COL] = {
    {'.', '.', '.', '.', '.', 'X', '.', '.', '.', '.', '.'},
    {'.', 'X', 'X', 'X', '.', 'X', '.', 'X', 'X', '.'},
    {'.', '.', '.', '.', '.', 'X', '.', '.', '.', '.'},
    {'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', 'X', '.'},
    {'.', '.', '.', '.', 'X', 'X', 'X', 'X', 'X', '.'},
    {'.', 'X', 'X', 'X', 'X', '.', '.', '.', 'X', '.'},
    {'.', '.', '.', '.', 'X', 'X', '.', 'X', 'X', '.'},
    {'X', 'X', 'X', 'X', '.', 'X', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', 'X', 'X', 'X', 'X', '.'},
    {'.', '.', 'X', 'X', '.', '.', '.', '.', '.', '.'},
};

Node nodes[ROW][COL];
bool closedList[ROW][COL];
Point path[MAX];
int path_index = 0;

float heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

void print_grid(Point start, Point end) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (i == start.x && j == start.y) {
                printf("S ");
            } else if (i == end.x && j == end.y) {
                printf("E ");
            } else {
                printf("%c ", grid[i][j]);
            }
        }
        printf("\n");
    }
}

void print_path() {
    for (int i = 0; i < path_index; i++) {
        printf("Path point: (%d, %d)\n", path[i].x, path[i].y);
    }
}

bool AStar(Point start, Point end) {
    int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    
    for (int i = 0; i < ROW; i++)
        for (int j = 0; j < COL; j++)
            closedList[i][j] = false;

    nodes[start.x][start.y].gCost = 0;
    nodes[start.x][start.y].hCost = heuristic(start, end);
    nodes[start.x][start.y].fCost = nodes[start.x][start.y].gCost + nodes[start.x][start.y].hCost;
    nodes[start.x][start.y].parent = start;

    Point openList[MAX];
    int openListCount = 0;
    openList[openListCount++] = start;

    while (openListCount > 0) {
        int minIndex = 0;
        for (int i = 1; i < openListCount; i++) {
            if (nodes[openList[i].x][openList[i].y].fCost < nodes[openList[minIndex].x][openList[minIndex].y].fCost) {
                minIndex = i;
            }
        }

        Point current = openList[minIndex];
        if (current.x == end.x && current.y == end.y) {
            // Build the path
            for (Point p = current; !(p.x == start.x && p.y == start.y);) {
                path[path_index++] = p;
                p = nodes[p.x][p.y].parent;
            }
            path[path_index++] = start;
            print_path();
            return true;
        }

        openList[minIndex] = openList[--openListCount];
        closedList[current.x][current.y] = true;

        for (int i = 0; i < 4; i++) {
            Point neighbor = {current.x + directions[i][0], current.y + directions[i][1]};
            if (neighbor.x < 0 || neighbor.x >= ROW || neighbor.y < 0 || neighbor.y >= COL)
                continue;
            if (grid[neighbor.x][neighbor.y] == 'X' || closedList[neighbor.x][neighbor.y])
                continue;

            float newGCost = nodes[current.x][current.y].gCost + 1;

            if (newGCost < nodes[neighbor.x][neighbor.y].gCost || nodes[neighbor.x][neighbor.y].gCost == 0) {
                nodes[neighbor.x][neighbor.y].gCost = newGCost;
                nodes[neighbor.x][neighbor.y].hCost = heuristic(neighbor, end);
                nodes[neighbor.x][neighbor.y].fCost = newGCost + nodes[neighbor.x][neighbor.y].hCost;
                nodes[neighbor.x][neighbor.y].parent = current;

                bool inOpenList = false;
                for (int j = 0; j < openListCount; j++) {
                    if (openList[j].x == neighbor.x && openList[j].y == neighbor.y) {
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
    printf("No path found!\n");
    return false;
}

int main() {
    Point start = {0, 0}; // Starting point
    Point end = {9, 9};   // End point

    printf("Initial Grid:\n");
    print_grid(start, end);

    printf("\nFinding path...\n");
    if (AStar(start, end)) {
        printf("Path found!\n");
    }

    return 0;
}