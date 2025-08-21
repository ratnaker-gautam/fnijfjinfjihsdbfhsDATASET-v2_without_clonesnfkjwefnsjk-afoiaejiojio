//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define OBSTACLE 1
#define PATH 0
#define START 2
#define END 3

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node *nodes;
    int size;
    int capacity;
} PriorityQueue;

typedef struct {
    int grid[HEIGHT][WIDTH];
    int cameFrom[HEIGHT][WIDTH];
    float gScore[HEIGHT][WIDTH];
    float fScore[HEIGHT][WIDTH];
} AStarState;

// Function prototypes
PriorityQueue* createPriorityQueue(int capacity);
void push(PriorityQueue* pq, Node node, float priority);
Node pop(PriorityQueue* pq);
bool isEmpty(PriorityQueue* pq);
float calculateH(Node a, Node b);
void reconstructPath(int cameFrom[HEIGHT][WIDTH], Node start, Node end);
bool isValid(int x, int y);
void aStarPathfind(AStarState* state, Node start, Node end);

int main() {
    AStarState state;
    memset(&state, 0, sizeof(state));

    // Initialize grid with obstacles
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if ((i == 2 && j < 5) || (i == 5 && j > 5)) {
                state.grid[i][j] = OBSTACLE; // Placing obstacles
            } else {
                state.grid[i][j] = PATH; // Starting with a path
            }
            // Initialize scores
            state.gScore[i][j] = INFINITY;
            state.fScore[i][j] = INFINITY;
            state.cameFrom[i][j] = -1;
        }
    }
    
    // Setting start and end points
    Node start = {0, 0};
    Node end = {7, 9};
    state.grid[start.y][start.x] = START;
    state.grid[end.y][end.x] = END;

    aStarPathfind(&state, start, end);
    return 0;
}

PriorityQueue* createPriorityQueue(int capacity) {
    PriorityQueue* pq = malloc(sizeof(PriorityQueue));
    pq->nodes = malloc(capacity * sizeof(Node));
    pq->size = 0;
    pq->capacity = capacity;
    return pq;
}

void push(PriorityQueue* pq, Node node, float priority) {
    if (pq->size < pq->capacity) {
        pq->nodes[pq->size++] = node;
    }
    // Sort by priority (naive method)
    for (int i = pq->size - 1; i > 0; i--) {
        if (priority < calculateH(pq->nodes[i], (Node){0, 0})) {
            Node temp = pq->nodes[i];
            pq->nodes[i] = pq->nodes[i - 1];
            pq->nodes[i - 1] = temp;
        }
    }
}

Node pop(PriorityQueue* pq) {
    return pq->nodes[--pq->size];
}

bool isEmpty(PriorityQueue* pq) {
    return pq->size == 0;
}

float calculateH(Node a, Node b) {
    return fabs(a.x - b.x) + fabs(a.y - b.y); // Manhattan distance
}

bool isValid(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

void aStarPathfind(AStarState* state, Node start, Node end) {
    PriorityQueue* pq = createPriorityQueue(100);
    state->gScore[start.y][start.x] = 0;
    state->fScore[start.y][start.x] = calculateH(start, end);
    push(pq, start, state->fScore[start.y][start.x]);

    while (!isEmpty(pq)) {
        Node current = pop(pq);
        if (current.x == end.x && current.y == end.y) {
            reconstructPath(state->cameFrom, start, end);
            return;
        }

        // Check neighbors
        const Node directions[4] = { {0, -1}, {0, 1}, {-1, 0}, {1, 0} };
        for (int i = 0; i < 4; i++) {
            Node neighbor = {current.x + directions[i].x, current.y + directions[i].y};

            if (isValid(neighbor.x, neighbor.y) && state->grid[neighbor.y][neighbor.x] != OBSTACLE) {
                float tentative_gScore = state->gScore[current.y][current.x] + 1;

                if (tentative_gScore < state->gScore[neighbor.y][neighbor.x]) {
                    state->cameFrom[neighbor.y][neighbor.x] = current.y * WIDTH + current.x; // Store path
                    state->gScore[neighbor.y][neighbor.x] = tentative_gScore;
                    state->fScore[neighbor.y][neighbor.x] = tentative_gScore + calculateH(neighbor, end);
                    push(pq, neighbor, state->fScore[neighbor.y][neighbor.x]);
                }
            }
        }
    }
    printf("No path found!\n");
}

void reconstructPath(int cameFrom[HEIGHT][WIDTH], Node start, Node end) {
    Node current = end;
    while (current.x != start.x || current.y != start.y) {
        printf("Path: (%d, %d)\n", current.x, current.y);
        int prevIndex = cameFrom[current.y][current.x];
        if (prevIndex == -1) {
            break;
        }
        current.x = prevIndex % WIDTH;
        current.y = prevIndex / WIDTH;
    }
    printf("Start: (%d, %d)\n", start.x, start.y);
}