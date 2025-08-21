//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX 10

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point points[MAX * MAX];
    int front;
    int rear;
} Queue;

typedef struct {
    int grid[MAX][MAX];
    int visited[MAX][MAX];
    int distance[MAX][MAX];
} Pathfinding;

void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

bool isFull(Queue *q) {
    return (q->rear + 1) % (MAX * MAX) == q->front;
}

bool isEmpty(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, Point p) {
    if (isFull(q)) return;
    if (q->front == -1) q->front = 0;
    q->rear = (q->rear + 1) % (MAX * MAX);
    q->points[q->rear] = p;
}

Point dequeue(Queue *q) {
    Point p = { -1, -1 };
    if (isEmpty(q)) return p;
    p = q->points[q->front];
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % (MAX * MAX);
    }
    return p;
}

bool isValid(int x, int y, Pathfinding *pf) {
    return (x >= 0 && x < MAX && y >= 0 && y < MAX && pf->grid[x][y] == 0 && !pf->visited[x][y]);
}

void bfs(Point start, Point end, Pathfinding *pf) {
    Queue q;
    initQueue(&q);
    enqueue(&q, start);
    pf->visited[start.x][start.y] = true;
    pf->distance[start.x][start.y] = 0;

    while (!isEmpty(&q)) {
        Point current = dequeue(&q);

        if (current.x == end.x && current.y == end.y) {
            printf("Path found with distance: %d\n", pf->distance[end.x][end.y]);
            return;
        }

        Point directions[] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
        for (int i = 0; i < 4; i++) {
            Point next = { current.x + directions[i].x, current.y + directions[i].y };
            if (isValid(next.x, next.y, pf)) {
                pf->visited[next.x][next.y] = true;
                pf->distance[next.x][next.y] = pf->distance[current.x][current.y] + 1;
                enqueue(&q, next);
            }
        }
    }
    printf("Path not found.\n");
}

void printGrid(Pathfinding *pf) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%d ", pf->grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Pathfinding pf;
    memset(&pf, 0, sizeof(Pathfinding));

    // Initialize the grid (0 = free space, 1 = obstacle)
    int initialGrid[MAX][MAX] = {
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 1, 0},
    };

    memcpy(pf.grid, initialGrid, sizeof(initialGrid));

    printf("Grid:\n");
    printGrid(&pf);

    Point start = {0, 0};
    Point end = {9, 9};

    printf("\nStarting BFS from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
    bfs(start, end, &pf);

    return 0;
}