//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <limits.h>

#define WIDTH 20
#define HEIGHT 15

typedef struct {
    int x;
    int y;
} Node;

typedef struct {
    Node *node;
    float g;
    float h;
    float f;
} OpenNode;

typedef struct {
    Node *node;
    OpenNode *parent;
} ClosedNode;

typedef struct {
    OpenNode *openNodes;
    int openNodeCount;
    ClosedNode *closedNodes;
    int closedNodeCount;
} AStar;

AStar *aStarCreate() {
    AStar *aStar = malloc(sizeof(AStar));
    aStar->openNodes = malloc(sizeof(OpenNode) * WIDTH * HEIGHT);
    aStar->openNodeCount = 0;
    aStar->closedNodes = malloc(sizeof(ClosedNode) * WIDTH * HEIGHT);
    aStar->closedNodeCount = 0;
    return aStar;
}

void aStarDestroy(AStar *aStar) {
    free(aStar->openNodes);
    free(aStar->closedNodes);
    free(aStar);
}

int aStarFindPath(
    AStar *aStar,
    Node *start,
    Node *goal,
    int (*isWalkable)(Node *node),
    float (*getHeuristic)(Node *node, Node *goal)
) {
    int i;
    OpenNode *openNode;
    ClosedNode *closedNode;

    aStar->openNodes[aStar->openNodeCount++] = (OpenNode){start, 0.0f, getHeuristic(start, goal), getHeuristic(start, goal)};

    while (aStar->openNodeCount > 0) {
        openNode = &aStar->openNodes[0];
        for (i = 1; i < aStar->openNodeCount; i++) {
            if (aStar->openNodes[i].f < openNode->f) {
                openNode = &aStar->openNodes[i];
            }
        }

        if (openNode->node->x == goal->x && openNode->node->y == goal->y) {
            return 1;
        }

        aStar->closedNodes[aStar->closedNodeCount++] = (ClosedNode){openNode->node, openNode};
        aStar->openNodeCount--;
        for (i = openNode - aStar->openNodes; i < aStar->openNodeCount; i++) {
            aStar->openNodes[i] = aStar->openNodes[i + 1];
        }

        Node *neighbors[] = {
            {openNode->node->x - 1, openNode->node->y},
            {openNode->node->x + 1, openNode->node->y},
            {openNode->node->x, openNode->node->y - 1},
            {openNode->node->x, openNode->node->y + 1}
        };

        for (i = 0; i < 4; i++) {
            Node *neighbor = &neighbors[i];
            if (isWalkable(neighbor)) {
                closedNode = &aStar->closedNodes[aStar->closedNodeCount - 1];
                while (closedNode != NULL && closedNode->node->x != neighbor->x && closedNode->node->y != neighbor->y) {
                    closedNode = closedNode->parent;
                }

                if (closedNode == NULL) {
                    float g = openNode->g + 1.0f;
                    float h = getHeuristic(neighbor, goal);
                    float f = g + h;

                    for (closedNode = &aStar->closedNodes[aStar->closedNodeCount - 1]; closedNode != NULL && closedNode->node->x != neighbor->x && closedNode->node->y != neighbor->y; closedNode = closedNode->parent) {}

                    if (closedNode == NULL) {
                        openNode = &aStar->openNodes[aStar->openNodeCount++];
                        openNode->node = neighbor;
                        openNode->g = g;
                        openNode->h = h;
                        openNode->f = f;
                    }
                }
            }
        }
    }

    return 0;
}

int main() {
    AStar *aStar = aStarCreate();
    Node start = {0, 0};
    Node goal = {WIDTH - 1, HEIGHT - 1};
    int isWalkable(Node *node) { return 0 <= node->x && node->x < WIDTH && 0 <= node->y && node->y < HEIGHT; }
    float getHeuristic(Node *node, Node *goal) { return fabsf(node->x - goal->x) + fabsf(node->y - goal->y); }

    if (aStarFindPath(aStar, &start, &goal, isWalkable, getHeuristic)) {
        ClosedNode *closedNode = &aStar->closedNodes[aStar->closedNodeCount - 1];
        while (closedNode->parent != NULL) {
            printf("(%d, %d)\n", closedNode->node->x, closedNode->node->y);
            closedNode = closedNode->parent;
        }
    } else {
        printf("No path found.\n");
    }

    aStarDestroy(aStar);
    return 0;
}