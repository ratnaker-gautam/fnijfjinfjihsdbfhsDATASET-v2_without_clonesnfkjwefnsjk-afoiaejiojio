//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <limits.h>

#define MAX 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int g; // Cost from start to the current node
    int h; // Heuristic cost from current node to goal
    int f; // Total cost
} Node;

Node* newNode(int x, int y, int g, int h) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->point.x = x;
    node->point.y = y;
    node->g = g;
    node->h = h;
    node->f = g + h;
    return node;
}

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y); // Manhattan distance
}

bool isValid(int maze[MAX][MAX], int visited[MAX][MAX], int rows, int cols, Point point) {
    return (point.x >= 0 && point.x < rows && point.y >= 0 && point.y < cols && 
            maze[point.x][point.y] == 0 && !visited[point.x][point.y]);
}

void printPath(Point path[], int n) {
    printf("Path from start to goal: \n");
    for (int i = 0; i < n; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

void aStar(int maze[MAX][MAX], Point start, Point goal, int rows, int cols) {
    bool visited[MAX][MAX] = {false};
    int dirX[] = {0, 0, 1, -1};
    int dirY[] = {1, -1, 0, 0}; // Movement directions: right, left, down, up
    Node* openList[MAX * MAX];
    int openSize = 0;

    openList[openSize++] = newNode(start.x, start.y, 0, heuristic(start, goal));
    Point path[MAX];
    int pathIndex = 0;

    while (openSize > 0) {
        // Sort Open List based on f
        for (int i = 0; i < openSize - 1; i++) {
            for (int j = i + 1; j < openSize; j++) {
                if (openList[i]->f > openList[j]->f) {
                    Node* temp = openList[i];
                    openList[i] = openList[j];
                    openList[j] = temp;
                }
            }
        }

        Node* current = openList[0]; // Node with the lowest f
        if (current->point.x == goal.x && current->point.y == goal.y) {
            path[pathIndex++] = current->point; // Store the path
            printPath(path, pathIndex);
            break;
        }

        // Move to the next node
        for (int i = 0; i < openSize - 1; i++) {
            openList[i] = openList[i + 1];
        }
        openSize--;
        visited[current->point.x][current->point.y] = true;

        for (int i = 0; i < 4; i++) {
            Point neighbor = {current->point.x + dirX[i], current->point.y + dirY[i]};
            if (isValid(maze, visited, rows, cols, neighbor)) {
                int gCost = current->g + 1; // Cost from start to this node
                Node* neighborNode = newNode(neighbor.x, neighbor.y, gCost, heuristic(neighbor, goal));

                int j;
                for (j = 0; j < openSize; j++) {
                    if (openList[j]->point.x == neighborNode->point.x && openList[j]->point.y == neighborNode->point.y &&
                        openList[j]->g <= neighborNode->g) {
                        break; // Existing node in Open List with less cost
                    }
                }

                if (j == openSize) {
                    openList[openSize++] = neighborNode; // Add to Open List
                    path[pathIndex++] = current->point; // Keep track of the path
                }

                free(neighborNode);
            }
        }

        free(current);
    }
}

int main() {
    int maze[MAX][MAX] = { 
        {0, 0, 0, 0, 1},
        {1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 0}
    };
    Point start = {0, 0};
    Point goal = {4, 4};
    aStar(maze, start, goal, 5, 5);
    return 0;
}