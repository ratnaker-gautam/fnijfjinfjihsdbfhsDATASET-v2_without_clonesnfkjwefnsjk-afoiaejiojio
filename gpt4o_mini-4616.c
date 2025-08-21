//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>

#define N 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pt;
    int dist;
} QueueNode;

typedef struct {
    QueueNode* array;
    int rear, front, size;
} Queue;

Queue* createQueue(int size) {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->size = size;
    queue->front = queue->rear = 0;
    queue->array = (QueueNode*)malloc(size * sizeof(QueueNode));
    return queue;
}

bool isFull(Queue* queue) {
    return (queue->rear + 1) % queue->size == queue->front;
}

bool isEmpty(Queue* queue) {
    return queue->front == queue->rear;
}

void enqueue(Queue* queue, QueueNode item) {
    if (!isFull(queue)) {
        queue->array[queue->rear] = item;
        queue->rear = (queue->rear + 1) % queue->size;
    }
}

QueueNode dequeue(Queue* queue) {
    QueueNode item = { .pt = { -1, -1 }, .dist = INT_MAX };
    if (!isEmpty(queue)) {
        item = queue->array[queue->front];
        queue->front = (queue->front + 1) % queue->size;
    }
    return item;
}

bool isSafe(int row, int col, int grid[N][N], bool visited[N][N]) {
    return (row >= 0) && (row < N) && (col >= 0) && (col < N) && (grid[row][col] == 1 && !visited[row][col]);
}

void printPath(Point parent[N][N], Point dest) {
    if (parent[dest.x][dest.y].x == -1 && parent[dest.x][dest.y].y == -1) {
        printf("Path: (%d, %d) ", dest.x, dest.y);
        return;
    }

    printPath(parent, parent[dest.x][dest.y]);
    printf("-> (%d, %d) ", dest.x, dest.y);
}

void BFS(int grid[N][N], Point src, Point dest) {
    if (grid[src.x][src.y] == 0 || grid[dest.x][dest.y] == 0) {
        printf("No path exists.\n");
        return;
    }

    bool visited[N][N];
    memset(visited, false, sizeof(visited));

    Queue* queue = createQueue(N * N);
    visited[src.x][src.y] = true;

    Point parent[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            parent[i][j] = (Point){-1, -1};
        }
    }

    QueueNode start = { src, 0 };
    enqueue(queue, start);

    int row[] = { -1, 0, 0, 1 };
    int col[] = { 0, -1, 1, 0 };

    while (!isEmpty(queue)) {
        QueueNode curr = dequeue(queue);

        if (curr.pt.x == dest.x && curr.pt.y == dest.y) {
            printf("Shortest path distance: %d\n", curr.dist);
            printPath(parent, dest);
            printf("\n");
            return;
        }

        for (int i = 0; i < 4; i++) {
            int adjRow = curr.pt.x + row[i];
            int adjCol = curr.pt.y + col[i];

            if (isSafe(adjRow, adjCol, grid, visited)) {
                visited[adjRow][adjCol] = true;
                parent[adjRow][adjCol] = curr.pt;
                QueueNode next = { {adjRow, adjCol}, curr.dist + 1 };
                enqueue(queue, next);
            }
        }
    }

    printf("No path exists from source to destination.\n");
}

int main() {
    int grid[N][N] = {
        { 1, 0, 1, 1, 1, 0, 1, 1, 1, 1 },
        { 1, 0, 0, 0, 1, 0, 1, 0, 0, 1 },
        { 1, 1, 1, 1, 1, 1, 0, 1, 1, 1 },
        { 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 1, 1, 1, 1, 1, 0, 1, 1, 1 },
        { 0, 0, 0, 0, 0, 1, 0, 0, 0, 1 },
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
    };

    Point src = {0, 0};
    Point dest = {9, 9};

    BFS(grid, src, dest);

    return 0;
}