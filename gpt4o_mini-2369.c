//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE '#'
#define EMPTY '.'
#define START 'S'
#define GOAL 'G'

// Node structure to hold information about the cells
typedef struct {
    int x, y;
    float gCost, hCost, fCost;
    struct Node* parent;
} Node;

// Priority Queue to manage nodes for A* algorithm
typedef struct {
    Node** nodes;
    int capacity;
    int size;
} PriorityQueue;

void addToPriorityQueue(PriorityQueue* pq, Node* node);
Node* popFromPriorityQueue(PriorityQueue* pq);
bool isInPriorityQueue(PriorityQueue* pq, Node* node);

// For creating and managing nodes
Node* createNode(int x, int y, Node* parent) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->gCost = 0;
    node->hCost = 0;
    node->fCost = 0;
    node->parent = parent;
    return node;
}

float calculateH(int x1, int y1, int x2, int y2) {
    return fabs(x1 - x2) + fabs(y1 - y2); // Manhattan Distance
}

void initializeGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY; // Fill the grid with empty spaces
        }
    }
    grid[1][1] = OBSTACLE; // Adding some obstacles
    grid[2][1] = OBSTACLE;
    grid[3][1] = OBSTACLE;
    grid[5][5] = OBSTACLE;
    grid[6][5] = OBSTACLE;
    grid[7][5] = OBSTACLE;
    grid[0][0] = START; // Start point
    grid[9][9] = GOAL;  // Goal point
}

bool isValid(int x, int y, char grid[HEIGHT][WIDTH]) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[y][x] != OBSTACLE);
}

void aStar(char grid[HEIGHT][WIDTH], Node* start, Node* goal) {
    PriorityQueue pq;
    pq.capacity = 100;
    pq.size = 0;
    pq.nodes = (Node**)malloc(pq.capacity * sizeof(Node*));

    start->gCost = 0;
    start->hCost = calculateH(start->x, start->y, goal->x, goal->y);
    start->fCost = start->gCost + start->hCost;
    addToPriorityQueue(&pq, start);

    while (pq.size > 0) {
        Node* current = popFromPriorityQueue(&pq);

        if (current->x == goal->x && current->y == goal->y) {
            printf("Reached goal at (%d, %d)!\n", goal->x, goal->y);
            Node* temp = current;
            while (temp) {
                grid[temp->y][temp->x] = '*'; // Mark the path
                temp = temp->parent;
            }
            break;
        }

        int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (int i = 0; i < 4; i++) {
            int newX = current->x + directions[i][0];
            int newY = current->y + directions[i][1];

            if (isValid(newX, newY, grid)) {
                Node* neighbor = createNode(newX, newY, current);
                neighbor->gCost = current->gCost + 1;
                neighbor->hCost = calculateH(newX, newY, goal->x, goal->y);
                neighbor->fCost = neighbor->gCost + neighbor->hCost;

                if (!isInPriorityQueue(&pq, neighbor)) {
                    addToPriorityQueue(&pq, neighbor);
                } else {
                    free(neighbor);
                }
            }
        }

        free(current); // Free the current node
    }

    for (int i = 0; i < pq.size; i++) {
        free(pq.nodes[i]);
    }
    free(pq.nodes);
}

int main() {
    char grid[HEIGHT][WIDTH];
    initializeGrid(grid);

    Node* start = createNode(0, 0, NULL);
    Node* goal = createNode(9, 9, NULL);

    aStar(grid, start, goal);

    // Print grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }

    free(start);
    free(goal);

    return 0;
}

void addToPriorityQueue(PriorityQueue* pq, Node* node) {
    // Add node and maintain the priority queue based on fCost
    if (pq->size == pq->capacity) {
        pq->capacity *= 2;
        pq->nodes = realloc(pq->nodes, pq->capacity * sizeof(Node*));
    }
    
    pq->nodes[pq->size++] = node;
    for (int i = pq->size - 1; i > 0; i--) {
        if (pq->nodes[i]->fCost < pq->nodes[(i - 1) / 2]->fCost) {
            Node* temp = pq->nodes[i];
            pq->nodes[i] = pq->nodes[(i - 1) / 2];
            pq->nodes[(i - 1) / 2] = temp;
        } else {
            break;
        }
    }
}

Node* popFromPriorityQueue(PriorityQueue* pq) {
    if (pq->size == 0) return NULL;
    Node* result = pq->nodes[0];
    pq->nodes[0] = pq->nodes[--pq->size];

    // Heapify down
    int index = 0;
    while (index < pq->size) {
        int smallest = index;
        if (2 * index + 1 < pq->size && pq->nodes[2 * index + 1]->fCost < pq->nodes[smallest]->fCost) {
            smallest = 2 * index + 1;
        }
        if (2 * index + 2 < pq->size && pq->nodes[2 * index + 2]->fCost < pq->nodes[smallest]->fCost) {
            smallest = 2 * index + 2;
        }
        if (smallest == index) break;

        Node* temp = pq->nodes[index];
        pq->nodes[index] = pq->nodes[smallest];
        pq->nodes[smallest] = temp;

        index = smallest;
    }

    return result;
}

bool isInPriorityQueue(PriorityQueue* pq, Node* node) {
    for (int i = 0; i < pq->size; i++) {
        if (pq->nodes[i]->x == node->x && pq->nodes[i]->y == node->y) {
            return true;
        }
    }
    return false;
}