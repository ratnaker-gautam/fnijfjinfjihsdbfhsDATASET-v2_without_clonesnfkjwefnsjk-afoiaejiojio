//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NODES 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point point;
    int f, g, h;
    struct Node* parent;
} Node;

Node* openList[MAX_NODES];
Node* closedList[MAX_NODES];
int openListCount = 0;
int closedListCount = 0;

bool isInList(Node** list, int count, Point point) {
    for (int i = 0; i < count; i++) {
        if (list[i]->point.x == point.x && list[i]->point.y == point.y) {
            return true;
        }
    }
    return false;
}

int calculateH(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void addToOpenList(Node* node) {
    openList[openListCount++] = node;
}

void removeFromOpenList(Point point) {
    for (int i = 0; i < openListCount; i++) {
        if (openList[i]->point.x == point.x && openList[i]->point.y == point.y) {
            for (int j = i; j < openListCount - 1; j++) {
                openList[j] = openList[j + 1];
            }
            openListCount--;
            break;
        }
    }
}

Node* getLowestF() {
    Node* lowest = openList[0];
    for (int i = 1; i < openListCount; i++) {
        if (openList[i]->f < lowest->f) {
            lowest = openList[i];
        }
    }
    return lowest;
}

void printPath(Node* target) {
    Node* current = target;
    while (current != NULL) {
        printf(" -> (%d, %d)", current->point.x, current->point.y);
        current = current->parent;
    }
    printf("\nYay! Found the path! 🎉\n");
}

void aStar(Point start, Point target) {
    Node startNode = {start, 0, 0, calculateH(start, target), NULL};
    addToOpenList(&startNode);

    while (openListCount > 0) {
        Node* currentNode = getLowestF();

        if (currentNode->point.x == target.x && currentNode->point.y == target.y) {
            printf("Path found! 🌟 Starting from: ");
            printPath(currentNode);
            return;
        }

        removeFromOpenList(currentNode->point);
        closedList[closedListCount++] = currentNode;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if ((dx == 0 && dy == 0) || (abs(dx) == abs(dy))) {
                    continue; // Skip the current node and diagonals
                }
                
                Point neighbor = {currentNode->point.x + dx, currentNode->point.y + dy};
                if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT) {
                    continue; // Out of bounds
                }
                
                if (isInList(closedList, closedListCount, neighbor)) {
                    continue; // Already evaluated
                }

                int gCost = currentNode->g + 1;
                Node* neighborNode = (Node*)malloc(sizeof(Node));
                neighborNode->point = neighbor;
                neighborNode->g = gCost;
                neighborNode->h = calculateH(neighbor, target);
                neighborNode->f = gCost + neighborNode->h;
                neighborNode->parent = currentNode;

                if (!isInList(openList, openListCount, neighbor)) {
                    addToOpenList(neighborNode);
                } else {
                    // Check if this path is better
                    for (int i = 0; i < openListCount; i++) {
                        if (openList[i]->point.x == neighbor.x && openList[i]->point.y == neighbor.y && 
                            gCost < openList[i]->g) {
                            openList[i]->g = gCost;
                            openList[i]->f = gCost + openList[i]->h;
                            openList[i]->parent = currentNode;
                        }
                    }
                    free(neighborNode);
                }
            }
        }
    }

    printf("Oh no! No path found! 😢\n");
}

int main() {
    Point start = {0, 0};
    Point target = {9, 9};
    
    printf("Starting pathfinding adventure! 🚀 From [%d,%d] to [%d,%d]!\n", start.x, start.y, target.x, target.y);
    
    aStar(start, target);

    return 0;
}