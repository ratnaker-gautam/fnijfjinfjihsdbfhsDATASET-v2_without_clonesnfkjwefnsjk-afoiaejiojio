//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define N 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point point;
    int cost;
    int heuristic;
    int f;
} Node;

Node openList[N * N];
int openCount = 0;
bool closedList[N][N] = {false};

int maze[N][N] = {
    {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 0, 1, 1, 1, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {1, 1, 1, 1, 1, 0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0}
};

int startX = 0, startY = 0;
int goalX = 9, goalY = 9;

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addToOpenList(Point point, int cost, int heuristic) {
    openList[openCount].point = point;
    openList[openCount].cost = cost;
    openList[openCount].heuristic = heuristic;
    openList[openCount].f = cost + heuristic; 
    openCount++;
}

bool isInClosedList(Point point) {
    return closedList[point.x][point.y];
}

bool isInOpenList(Point point) {
    for (int i = 0; i < openCount; i++) {
        if (openList[i].point.x == point.x && openList[i].point.y == point.y)
            return true;
    }
    return false;
}

bool isGoal(Point point) {
    return point.x == goalX && point.y == goalY;
}

void clearOpenList() {
    openCount = 0;
}

void printMaze() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (closedList[i][j]) {
                printf("X ");
            } else if (maze[i][j] == 1) {
                printf("# ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void findPath() {
    Point start = {startX, startY};
    addToOpenList(start, 0, heuristic(start, (Point){goalX, goalY}));

    while (openCount > 0) {
        // Find the node with the lowest f value
        int bestIndex = 0;
        for (int i = 1; i < openCount; i++) {
            if (openList[i].f < openList[bestIndex].f) {
                bestIndex = i;
            }
        }
        
        Node currentNode = openList[bestIndex];
        
        if (isGoal(currentNode.point)) {
            printf("Path to the goal found!\n");
            printMaze();
            return;
        }
        
        // Remove current node from open list
        for (int i = bestIndex; i < openCount - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openCount--;

        closedList[currentNode.point.x][currentNode.point.y] = true;

        // Check possible movements: Up, Down, Left, Right
        Point directions[4] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
        for (int d = 0; d < 4; d++) {
            Point neighbor = {currentNode.point.x + directions[d].x, currentNode.point.y + directions[d].y};

            if (neighbor.x < 0 || neighbor.x >= N || neighbor.y < 0 || neighbor.y >= N || 
                maze[neighbor.x][neighbor.y] == 1 || isInClosedList(neighbor)) {
                continue; 
            }

            int newCost = currentNode.cost + 1; 
            if (!isInOpenList(neighbor)) {
                addToOpenList(neighbor, newCost, heuristic(neighbor, (Point){goalX, goalY}));
            }
        }
    }
    printf("No Path Found!\n");
}

int main() {
    printf("Welcome to the Maze Pathfinder!\n");
    printf("Finding a way through the maze...\n");
    findPath();
    return 0;
}