//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX 20
#define INF 9999

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int g, h, f;
    bool walkable;
} Node;

Node grid[MAX][MAX];
Node* openList[MAX * MAX];
Node* closedList[MAX * MAX];
int openCount = 0, closedCount = 0;

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

void addToList(Node* list[], int* count, Node* node) {
    list[*count] = node;
    (*count)++;
}

bool isInList(Node* list[], int count, Node* node) {
    for (int i = 0; i < count; i++) {
        if (list[i] == node) return true;
    }
    return false;
}

Node* getLowestFCostNode(Node* list[], int count) {
    Node* lowest = list[0];
    for (int i = 1; i < count; i++) {
        if (list[i]->f < lowest->f) {
            lowest = list[i];
        }
    }
    return lowest;
}

void createGrid() {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            grid[i][j].pos.x = i;
            grid[i][j].pos.y = j;
            grid[i][j].g = INF;
            grid[i][j].h = 0;
            grid[i][j].f = 0;
            grid[i][j].walkable = true;
        }
    }

    // Adding some obstacles
    for (int i = 1; i < 5; i++) {
        grid[3][i].walkable = false; // Example horizontal barrier
    }
}

void printPath(Node* node) {
    if (node->g == INF) return;
    printf("-> (%d, %d) ", node->pos.x, node->pos.y);
    printPath(&grid[node->pos.x][node->pos.y - 1]); // Parent as previous node
}

void aStar(Point start, Point goal) {
    grid[start.x][start.y].g = 0;
    grid[start.x][start.y].h = heuristic(start, goal);
    grid[start.x][start.y].f = grid[start.x][start.y].h;

    addToList(openList, &openCount, &grid[start.x][start.y]);

    while (openCount > 0) {
        Node* current = getLowestFCostNode(openList, openCount);
        if (current->pos.x == goal.x && current->pos.y == goal.y) {
            printf("Path Found: ");
            printPath(current);
            return;
        }

        // Remove current from openList and add to closedList
        for (int i = 0; i < openCount; i++) {
            if (openList[i] == current) {
                openList[i] = openList[--openCount]; // Move last to current
                break;
            }
        }
        closedList[closedCount++] = current;

        // Check neighbors
        for (int x = -1; x <= 1; x++) {
            for (int y = -1; y <= 1; y++) {
                if (abs(x) == abs(y)) continue; // Skip diagonal neighbors
                int newX = current->pos.x + x;
                int newY = current->pos.y + y;

                // Check bounds and walkability
                if (newX < 0 || newY < 0 || newX >= MAX || newY >= MAX || !grid[newX][newY].walkable)
                    continue;

                Node* neighbor = &grid[newX][newY];
                int tentativeG = current->g + 1;

                if (tentativeG < neighbor->g) {
                    neighbor->g = tentativeG;
                    neighbor->h = heuristic(neighbor->pos, goal);
                    neighbor->f = neighbor->g + neighbor->h;

                    if (!isInList(openList, openCount, neighbor)) {
                        addToList(openList, &openCount, neighbor);
                    }
                }
            }
        }
    }

    printf("No Path Found!\n");
}

int main() {
    Point start = {0, 0};
    Point goal = {5, 10};
    
    createGrid();
    
    aStar(start, goal);
    
    return 0;
}