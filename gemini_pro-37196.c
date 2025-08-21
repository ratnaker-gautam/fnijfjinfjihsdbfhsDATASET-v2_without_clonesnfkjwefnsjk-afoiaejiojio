//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point point;
    int distance;
    int heuristic;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} PriorityQueue;

PriorityQueue* createPriorityQueue() {
    PriorityQueue* queue = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    queue->nodes = (Node**)malloc(sizeof(Node*) * 10);
    queue->size = 0;
    queue->capacity = 10;
    return queue;
}

void destroyPriorityQueue(PriorityQueue* queue) {
    free(queue->nodes);
    free(queue);
}

void insertPriorityQueue(PriorityQueue* queue, Node* node) {
    if (queue->size == queue->capacity) {
        queue->nodes = (Node**)realloc(queue->nodes, sizeof(Node*) * queue->capacity * 2);
        queue->capacity *= 2;
    }
    int i;
    for (i = queue->size - 1; i >= 0; i--) {
        if (node->distance + node->heuristic < queue->nodes[i]->distance + queue->nodes[i]->heuristic) {
            queue->nodes[i + 1] = queue->nodes[i];
        } else {
            break;
        }
    }
    queue->nodes[i + 1] = node;
    queue->size++;
}

Node* popPriorityQueue(PriorityQueue* queue) {
    if (queue->size == 0) {
        return NULL;
    }
    Node* node = queue->nodes[0];
    int i;
    for (i = 0; i < queue->size - 1; i++) {
        queue->nodes[i] = queue->nodes[i + 1];
    }
    queue->size--;
    return node;
}

int isPointEqual(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}

int isPointInArray(Point point, Point* points, int size) {
    int i;
    for (i = 0; i < size; i++) {
        if (isPointEqual(point, points[i])) {
            return 1;
        }
    }
    return 0;
}

Node* createNode(Point point, int distance, int heuristic) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->point = point;
    node->distance = distance;
    node->heuristic = heuristic;
    return node;
}

void destroyNode(Node* node) {
    free(node);
}

int calculateHeuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int main() {
    char map[MAP_HEIGHT][MAP_WIDTH];
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '.';
        }
    }
    map[0][0] = 'S';
    map[MAP_HEIGHT - 1][MAP_WIDTH - 1] = 'G';
    for (int i = 0; i < 10; i++) {
        map[1][i] = '#';
    }
    for (int i = 0; i < 10; i++) {
        map[i][5] = '#';
    }
    for (int i = 0; i < 10; i++) {
        map[7][i] = '#';
    }

    Point start = {0, 0};
    Point goal = {MAP_HEIGHT - 1, MAP_WIDTH - 1};

    PriorityQueue* openQueue = createPriorityQueue();
    insertPriorityQueue(openQueue, createNode(start, 0, calculateHeuristic(start, goal)));

    Point** closedList = (Point**)malloc(sizeof(Point*) * MAP_HEIGHT * MAP_WIDTH);
    int closedListSize = 0;

    while (openQueue->size > 0) {
        Node* currentNode = popPriorityQueue(openQueue);
        if (isPointEqual(currentNode->point, goal)) {
            break;
        }
        closedList[closedListSize++] = &currentNode->point;
        Point neighbors[4] = {
            {currentNode->point.x - 1, currentNode->point.y},
            {currentNode->point.x + 1, currentNode->point.y},
            {currentNode->point.x, currentNode->point.y - 1},
            {currentNode->point.x, currentNode->point.y + 1},
        };
        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];
            if (neighbor.x < 0 || neighbor.x >= MAP_WIDTH || neighbor.y < 0 || neighbor.y >= MAP_HEIGHT ||
                isPointInArray(neighbor, closedList, closedListSize) || map[neighbor.y][neighbor.x] == '#') {
                continue;
            }
            int distance = currentNode->distance + 1;
            int heuristic = calculateHeuristic(neighbor, goal);
            insertPriorityQueue(openQueue, createNode(neighbor, distance, heuristic));
        }
        destroyNode(currentNode);
    }
    
    destroyPriorityQueue(openQueue);
    free(closedList);

    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
    return 0;
}