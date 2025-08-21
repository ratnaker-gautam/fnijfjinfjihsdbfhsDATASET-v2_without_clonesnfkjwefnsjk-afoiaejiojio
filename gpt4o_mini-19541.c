//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 20
#define HEIGHT 20
#define MAX_NODES 400

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    float g; // Cost from start to current node
    float h; // Heuristic cost to end node
    float f; // Total cost
    Point parent;
} Node;

Node nodes[MAX_NODES];
bool closedSet[MAX_NODES];
int openSet[MAX_NODES];
int openSetSize = 0;
Point start, goal;

float heuristic(Point a, Point b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y);
}

int indexOf(Point p) {
    return p.y * WIDTH + p.x;
}

bool isInClosedSet(Point p) {
    return closedSet[indexOf(p)];
}

bool isInOpenSet(Point p) {
    for (int i = 0; i < openSetSize; i++) {
        if (nodes[openSet[i]].pos.x == p.x && nodes[openSet[i]].pos.y == p.y) {
            return true;
        }
    }
    return false;
}

void addToOpenSet(Node node) {
    openSet[openSetSize++] = indexOf(node.pos);
}

void reconstructPath(Node *node) {
    while (node) {
        printf("(%d, %d) ", node->pos.x, node->pos.y);
        if (node->parent.x == -1) break; // Starting point reached
        node = &nodes[indexOf(node->parent)];
    }
}

Node* getLowestFScoreNode() {
    Node* lowestNode = NULL;
    for (int i = 0; i < openSetSize; i++) {
        Node *currentNode = &nodes[openSet[i]];
        if (!lowestNode || currentNode->f < lowestNode->f) {
            lowestNode = currentNode;
        }
    }
    return lowestNode;
}

void aStar() {
    while (openSetSize > 0) {
        Node *currentNode = getLowestFScoreNode();
        if (currentNode->pos.x == goal.x && currentNode->pos.y == goal.y) {
            reconstructPath(currentNode);
            return;
        }
        
        closedSet[indexOf(currentNode->pos)] = true;
        
        Point neighbors[4] = {{currentNode->pos.x + 1, currentNode->pos.y},
                               {currentNode->pos.x - 1, currentNode->pos.y},
                               {currentNode->pos.x, currentNode->pos.y + 1},
                               {currentNode->pos.x, currentNode->pos.y - 1}};
        
        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            if (neighbor.x < 0 || neighbor.x >= WIDTH || neighbor.y < 0 || neighbor.y >= HEIGHT) continue;
            
            if (isInClosedSet(neighbor)) continue;

            float tentativeGScore = currentNode->g + 1;

            if (!isInOpenSet(neighbor)) {
                Node newNode = {neighbor, tentativeGScore, heuristic(neighbor, goal), 0, currentNode->pos};
                newNode.f = newNode.g + newNode.h;
                nodes[indexOf(neighbor)] = newNode;
                addToOpenSet(newNode);
            } else {
                Node *neighborNode = &nodes[indexOf(neighbor)];
                if (tentativeGScore < neighborNode->g) {
                    neighborNode->parent = currentNode->pos;
                    neighborNode->g = tentativeGScore;
                    neighborNode->f = neighborNode->g + neighborNode->h;
                }
            }
        }
    }
    printf("No path found.\n");
}

int main() {
    start = (Point) {0, 0};
    goal = (Point) {19, 19};
    
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].pos = (Point){i % WIDTH, i / WIDTH};
        nodes[i].g = INFINITY;
        nodes[i].h = heuristic(nodes[i].pos, goal);
        nodes[i].f = INFINITY;
        nodes[i].parent = (Point) {-1, -1};
        closedSet[i] = false;
    }

    nodes[indexOf(start)].g = 0;
    nodes[indexOf(start)].f = nodes[indexOf(start)].h;
    addToOpenSet(nodes[indexOf(start)]);

    aStar();

    return 0;
}