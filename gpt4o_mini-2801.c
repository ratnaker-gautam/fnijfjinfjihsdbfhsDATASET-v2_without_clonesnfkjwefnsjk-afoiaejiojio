//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define N 10 // Define the size of the grid
#define INF INT_MAX

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} MinHeap;

// Function prototypes
MinHeap* createMinHeap(int capacity);
void insertMinHeap(MinHeap* minHeap, Node node);
Node extractMin(MinHeap* minHeap);
int isEmpty(MinHeap* heap);
int isInMinHeap(MinHeap* minHeap, int x, int y);
void swap(Node* a, Node* b);
void minHeapify(MinHeap* minHeap, int idx);

int grid[N][N] = {
    {0, 1, 0, 0, 0, 0, 1, 0, 0, 0},
    {0, 1, 0, 0, 1, 1, 1, 0, 1, 0},
    {0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 1, 1, 1, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
};

int cost[N][N];      // Cost to reach each cell
int heuristic[N][N]; // Heuristic values for A*
Node parent[N][N];   // To track the path

// Directions
int dirX[] = {1, -1, 0, 0};
int dirY[] = {0, 0, 1, -1};

void calculateHeuristic(int goalX, int goalY) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            heuristic[i][j] = abs(goalX - i) + abs(goalY - j);
}

void aStar(int startX, int startY, int goalX, int goalY) {
    MinHeap* openSet = createMinHeap(N * N);
    memset(cost, INF, sizeof(cost));
    memset(parent, -1, sizeof(parent));
    cost[startX][startY] = 0;

    Node start = {startX, startY};
    insertMinHeap(openSet, start);

    while (!isEmpty(openSet)) {
        Node current = extractMin(openSet);
        int x = current.x, y = current.y;

        if (x == goalX && y == goalY) {
            printf("Path found:\n");
            
            while (parent[x][y].x != -1 && parent[x][y].y != -1) {
                printf("(%d, %d) -> ", x, y);
                Node temp = parent[x][y];
                x = temp.x;
                y = temp.y;
            }
            printf("(%d, %d)\n", startX, startY);
            return;
        }

        for (int i = 0; i < 4; i++) {
            int newX = x + dirX[i];
            int newY = y + dirY[i];

            if (newX >= 0 && newX < N && newY >= 0 && newY < N && grid[newX][newY] == 0) {
                int newCost = cost[x][y] + 1;

                if (newCost < cost[newX][newY]) {
                    cost[newX][newY] = newCost;
                    int f = newCost + heuristic[newX][newY];
                    if (!isInMinHeap(openSet, newX, newY)) {
                        Node neighbor = {newX, newY};
                        insertMinHeap(openSet, neighbor);
                    }
                    parent[newX][newY] = current;
                }
            }
        }
    }
    printf("No path found!\n");
}

MinHeap* createMinHeap(int capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->nodes = (Node*)malloc(capacity * sizeof(Node));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void insertMinHeap(MinHeap* minHeap, Node node) {
    if (minHeap->size >= minHeap->capacity) return;

    minHeap->nodes[minHeap->size++] = node;
    int i = minHeap->size - 1;
    while (i && cost[minHeap->nodes[i].x][minHeap->nodes[i].y] < cost[minHeap->nodes[(i-1)/2].x][minHeap->nodes[(i-1)/2].y]) {
        swap(&minHeap->nodes[i], &minHeap->nodes[(i-1)/2]);
        i = (i - 1) / 2;
    }
}

Node extractMin(MinHeap* minHeap) {
    if (isEmpty(minHeap)) {
        Node emptyNode = {-1, -1};
        return emptyNode;
    }

    Node root = minHeap->nodes[0];
    minHeap->nodes[0] = minHeap->nodes[--minHeap->size];
    minHeapify(minHeap, 0);
    return root;
}

int isEmpty(MinHeap* heap) {
    return heap->size == 0;
}

int isInMinHeap(MinHeap* minHeap, int x, int y) {
    for (int i = 0; i < minHeap->size; i++)
        if (minHeap->nodes[i].x == x && minHeap->nodes[i].y == y)
            return 1;
    return 0;
}

void swap(Node* a, Node* b) {
    Node temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(MinHeap* minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && cost[minHeap->nodes[left].x][minHeap->nodes[left].y] < cost[minHeap->nodes[smallest].x][minHeap->nodes[smallest].y])
        smallest = left;

    if (right < minHeap->size && cost[minHeap->nodes[right].x][minHeap->nodes[right].y] < cost[minHeap->nodes[smallest].x][minHeap->nodes[smallest].y])
        smallest = right;

    if (smallest != idx) {
        swap(&minHeap->nodes[smallest], &minHeap->nodes[idx]);
        minHeapify(minHeap, smallest);
    }
}

int main() {
    int startX = 0, startY = 0; // Start position
    int goalX = 9, goalY = 9;   // Goal position

    calculateHeuristic(goalX, goalY);
    aStar(startX, startY, goalX, goalY);
    return 0;
}