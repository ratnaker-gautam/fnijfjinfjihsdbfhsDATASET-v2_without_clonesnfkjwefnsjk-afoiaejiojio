//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX 10
#define INF 999999

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int gCost; // Cost from start to current node
    int hCost; // Heuristic cost from current to goal
    int fCost; // gCost + hCost
    bool blocked;
    bool closed;
    bool open;
} Node;

Node grid[MAX][MAX];

void initGrid() {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            grid[i][j].position.x = i;
            grid[i][j].position.y = j;
            grid[i][j].gCost = INF;
            grid[i][j].hCost = INF;
            grid[i][j].fCost = INF;
            grid[i][j].blocked = false;
            grid[i][j].closed = false;
            grid[i][j].open = false;
        }
    }
}

void setBlocked(int x, int y) {
    grid[x][y].blocked = true;
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addToOpenList(Point p) {
    Node* node = &grid[p.x][p.y];
    node->open = true;
    if (node->gCost + node->hCost < node->fCost) {
        node->fCost = node->gCost + node->hCost;
    }
}

void removeFromOpenList(Point p) {
    grid[p.x][p.y].open = false;
}

bool isOpen(Point p) {
    return grid[p.x][p.y].open;
}

bool isClosed(Point p) {
    return grid[p.x][p.y].closed;
}

void markAsClosed(Point p) {
    grid[p.x][p.y].closed = true;
}

bool isValid(Point p) {
    return (p.x >= 0) && (p.y >= 0) && (p.x < MAX) && (p.y < MAX) && !grid[p.x][p.y].blocked;
}

void addNeighbors(Point current, Point goal) {
    Point neighbors[4] = { {current.x-1, current.y}, {current.x+1, current.y},
                            {current.x, current.y-1}, {current.x, current.y+1} };
    for (int i = 0; i < 4; i++) {
        if (isValid(neighbors[i]) && !isOpen(neighbors[i]) && !isClosed(neighbors[i])) {
            grid[neighbors[i].x][neighbors[i].y].gCost = grid[current.x][current.y].gCost + 1;
            grid[neighbors[i].x][neighbors[i].y].hCost = heuristic(neighbors[i], goal);
            addToOpenList(neighbors[i]);
        }
    }
}

void findPath(Point start, Point goal) {
    grid[start.x][start.y].gCost = 0;
    grid[start.x][start.y].hCost = heuristic(start, goal);
    addToOpenList(start);

    while (true) {
        Point current = { -1, -1 };
        int lowestIndex = INF;

        for (int i = 0; i < MAX; i++) {
            for (int j = 0; j < MAX; j++) {
                if (isOpen((Point){i,j}) && grid[i][j].fCost < lowestIndex) {
                    lowestIndex = grid[i][j].fCost;
                    current = (Point){i,j};
                }
            }
        }

        if (current.x == -1 || current.y == -1) {
            printf("Path not found!\n");
            return;
        }

        if (current.x == goal.x && current.y == goal.y) {
            printf("Path found!\n");
            return;
        }

        removeFromOpenList(current);
        markAsClosed(current);
        addNeighbors(current, goal);
    }
}

int main() {
    initGrid();

    setBlocked(1, 0);
    setBlocked(1, 1);
    setBlocked(1, 2);
    setBlocked(1, 3);
    setBlocked(2, 3);
    setBlocked(3, 3);
    setBlocked(4, 3);

    Point start = {0, 0};
    Point goal = {4, 4};

    findPath(start, goal);

    return 0;
}