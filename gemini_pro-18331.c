//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct Node {
    Point position;
    float g;
    float h;
    float f;
    struct Node *parent;
} Node;

Node *openSet[MAX_WIDTH * MAX_HEIGHT];
int openSetSize = 0;

Node *closedSet[MAX_WIDTH * MAX_HEIGHT];
int closedSetSize = 0;

Node *startNode;
Node *endNode;

char map[MAX_WIDTH][MAX_HEIGHT];

float heuristic(Node *node) {
    return sqrtf((node->position.x - endNode->position.x) * (node->position.x - endNode->position.x) +
                (node->position.y - endNode->position.y) * (node->position.y - endNode->position.y));
}

float gScore(Node *node) {
    if (node == startNode) {
        return 0.0f;
    } else {
        return node->parent->g + 1.0f;
    }
}

float fScore(Node *node) {
    return node->g + node->h;
}

bool isWalkable(Point point) {
    return map[point.y][point.x] == '0';
}

void addOpenSet(Node *node) {
    openSet[openSetSize++] = node;
}

void removeOpenSet(Node *node) {
    for (int i = 0; i < openSetSize; i++) {
        if (openSet[i] == node) {
            openSet[i] = openSet[openSetSize - 1];
            openSetSize--;
        }
    }
}

void addToClosedSet(Node *node) {
    closedSet[closedSetSize++] = node;
}

Node *getLowestFScore() {
    Node *lowestFScoreNode = NULL;
    for (int i = 0; i < openSetSize; i++) {
        if (lowestFScoreNode == NULL || openSet[i]->f < lowestFScoreNode->f) {
            lowestFScoreNode = openSet[i];
        }
    }
    return lowestFScoreNode;
}

bool isEndNode(Node *node) {
    return node->position.x == endNode->position.x && node->position.y == endNode->position.y;
}

void reconstructPath(Node *node) {
    while (node != startNode) {
        map[node->position.y][node->position.x] = '*';
        node = node->parent;
    }
    map[node->position.y][node->position.x] = '*';
}

void aStar() {
    addOpenSet(startNode);

    while (openSetSize > 0) {
        Node *currentNode = getLowestFScore();

        if (isEndNode(currentNode)) {
            reconstructPath(currentNode);
            return;
        }

        removeOpenSet(currentNode);
        addToClosedSet(currentNode);

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (i == 0 && j == 0) {
                    continue;
                }

                Point neighborPosition = {currentNode->position.x + i, currentNode->position.y + j};
                if (neighborPosition.x >= 0 && neighborPosition.x < MAX_WIDTH && neighborPosition.y >= 0 &&
                    neighborPosition.y < MAX_HEIGHT && isWalkable(neighborPosition)) {
                    Node *neighborNode = (Node *) malloc(sizeof(Node));
                    neighborNode->position = neighborPosition;
                    neighborNode->g = gScore(neighborNode);
                    neighborNode->h = heuristic(neighborNode);
                    neighborNode->f = fScore(neighborNode);
                    neighborNode->parent = currentNode;

                    if (isWalkable(neighborPosition)) {
                        addOpenSet(neighborNode);
                    }
                }
            }
        }
    }
}

void initMap() {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            map[i][j] = '1';
        }
    }
}

void printMap() {
    for (int i = 0; i < MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Let's investigate 221B Baker Street, London
    initMap();

    // Set Baker Street as the starting point
    startNode = (Node *) malloc(sizeof(Node));
    startNode->position.x = 0;
    startNode->position.y = 0;

    // Set the Diogenes Club as the destination
    endNode = (Node *) malloc(sizeof(Node));
    endNode->position.x = 99;
    endNode->position.y = 99;

    // Add obstacles to the map
    map[5][5] = '0';
    map[10][10] = '0';
    map[15][15] = '0';
    map[20][20] = '0';

    // Perform A* pathfinding
    aStar();

    // Print the resulting path
    printMap();

    return 0;
}