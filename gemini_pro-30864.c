//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>

// Custom data structures for storing map and path information
typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int gCost, hCost, fCost;
    struct Node* parent;
} Node;

// Map parameters
#define MAP_WIDTH 100
#define MAP_HEIGHT 100
char map[MAP_WIDTH][MAP_HEIGHT];

// Global variables for the A* algorithm
Node* openSet[MAP_WIDTH * MAP_HEIGHT];
int openSetSize = 0;
Node* closedSet[MAP_WIDTH * MAP_HEIGHT];
int closedSetSize = 0;
Node* startNode, *endNode;

// Helper functions for working with points and nodes
Point pointAdd(Point p1, Point p2) {
    Point sum;
    sum.x = p1.x + p2.x;
    sum.y = p1.y + p2.y;
    return sum;
}

int pointDistance(Point p1, Point p2) {
    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}

// Dijkstra-style heap operations for the open set
void openSetInsert(Node* node) {
    openSet[openSetSize++] = node;
}

void openSetRemove(Node* node) {
    int i = 0;
    while (i < openSetSize && openSet[i] != node) i++;
    if (i < openSetSize - 1) {
        openSet[i] = openSet[openSetSize - 1];
    }
    openSetSize--;
}

Node* openSetGetMin() {
    int minIndex = 0, i;
    for (i = 1; i < openSetSize; i++) {
        if (openSet[i]->fCost < openSet[minIndex]->fCost) {
            minIndex = i;
        }
    }
    return openSet[minIndex];
}

// A* algorithm implementation
Node* aStarSearch() {
    // Initialize the open and closed sets
    openSetInsert(startNode);

    while (openSetSize > 0) {
        // Get the node with the lowest fCost from the open set
        Node* current = openSetGetMin();
        openSetRemove(current);

        // Check if we have reached the end node
        if (current == endNode) {
            return current;
        }

        // Add the current node to the closed set
        closedSet[closedSetSize++] = current;

        // Check all adjacent nodes
        int dx[] = { 0, 1, 0, -1 };
        int dy[] = { 1, 0, -1, 0 };
        for (int i = 0; i < 4; i++) {
            Point neighborPos = pointAdd(current->pos, (Point) { dx[i], dy[i] });
            if (neighborPos.x >= 0 && neighborPos.x < MAP_WIDTH && neighborPos.y >= 0 && neighborPos.y < MAP_HEIGHT && map[neighborPos.x][neighborPos.y] != '#') {
                Node* neighbor = (Node*) malloc(sizeof(Node));
                neighbor->pos = neighborPos;

                // Calculate the gCost, hCost, and fCost
                neighbor->gCost = current->gCost + 1;
                neighbor->hCost = pointDistance(neighborPos, endNode->pos);
                neighbor->fCost = neighbor->gCost + neighbor->hCost;

                // Check if the neighbor is already in the open or closed sets
                int openSetIndex = 0, closedSetIndex = 0;
                while (openSetIndex < openSetSize && openSet[openSetIndex] != neighbor) openSetIndex++;
                while (closedSetIndex < closedSetSize && closedSet[closedSetIndex] != neighbor) closedSetIndex++;

                // If the neighbor is not in the open set or has a higher gCost in the open set, add it to the open set
                if (openSetIndex == openSetSize && closedSetIndex == closedSetSize) {
                    openSetInsert(neighbor);
                    neighbor->parent = current;
                } else if (openSetIndex < openSetSize && neighbor->gCost < openSet[openSetIndex]->gCost) {
                    openSet[openSetIndex] = neighbor;
                    neighbor->parent = current;
                }
            }
        }
    }

    // No path found
    return NULL;
}

// Helper function to print the map with the path on it
void printMapWithPath(Node* endNode) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (endNode != NULL && x == endNode->pos.x && y == endNode->pos.y) {
                printf("E");
            } else if (startNode != NULL && x == startNode->pos.x && y == startNode->pos.y) {
                printf("S");
            } else if (map[x][y] == '#') {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the map
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (rand() % 100 < 20) {
                map[x][y] = '#';
            } else {
                map[x][y] = '.';
            }
        }
    }

    // Set the start and end points
    startNode = (Node*) malloc(sizeof(Node));
    startNode->pos = (Point) { 1, 1 };
    endNode = (Node*) malloc(sizeof(Node));
    endNode->pos = (Point) { MAP_WIDTH - 2, MAP_HEIGHT - 2 };

    // Run the A* algorithm
    Node* pathEndNode = aStarSearch();

    // Print the map with the path on it
    printMapWithPath(pathEndNode);

    return 0;
}