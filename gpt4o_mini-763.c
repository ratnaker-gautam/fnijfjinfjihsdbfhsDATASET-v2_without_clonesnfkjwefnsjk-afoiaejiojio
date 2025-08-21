//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>

#define N 10 // Size of the grid
#define MAX_QUEUE_SIZE 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point points[MAX_QUEUE_SIZE];
    int front, rear;
} Queue;

typedef struct {
    int distance[N][N];
    bool visited[N][N];
    Point predecessor[N][N];
} Graph;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = -1;
    q->rear = -1;
    return q;
}

bool isEmpty(Queue* q) {
    return q->rear == -1;
}

void enqueue(Queue* q, Point p) {
    if (q->rear == MAX_QUEUE_SIZE - 1)
        return; // Queue is full
    if (q->front == -1)
        q->front = 0;
    q->rear++;
    q->points[q->rear] = p;
}

Point dequeue(Queue* q) {
    Point p = q->points[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1; // Queue is empty
    } else {
        q->front++;
    }
    return p;
}

bool isWithinBounds(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N);
}

void initializeGraph(Graph* g) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            g->distance[i][j] = INT_MAX;
            g->visited[i][j] = false;
            g->predecessor[i][j] = (Point){-1, -1};
        }
    }
}

void printPath(Point p) {
    if (p.x == -1) return; // Base case
    printPath((Point){p.x, p.y});
    printf(" -> (%d, %d)", p.x, p.y);
}

void bfs(Graph* g, Point start, Point end) {
    Queue* q = createQueue();
    enqueue(q, start);
    g->distance[start.x][start.y] = 0;
    g->visited[start.x][start.y] = true;

    int directions[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };

    while (!isEmpty(q)) {
        Point current = dequeue(q);

        if (current.x == end.x && current.y == end.y) {
            printf("Path found: ");
            printPath(end);
            printf("\n");
            free(q);
            return;
        }

        for (int i = 0; i < 4; ++i) {
            int newX = current.x + directions[i][0];
            int newY = current.y + directions[i][1];

            if (isWithinBounds(newX, newY) && !g->visited[newX][newY]) {
                g->visited[newX][newY] = true;
                g->distance[newX][newY] = g->distance[current.x][current.y] + 1;
                g->predecessor[newX][newY] = current;

                enqueue(q, (Point){newX, newY});
            }
        }
    }
    printf("No path found.\n");
    free(q);
}

int main() {
    Graph g;
    initializeGraph(&g);

    // Set up a simple 10x10 grid with some obstacles
    int obstacles[N][N] = {
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 0, 1, 1, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 1, 0, 0, 0, 0}
    };

    // Define start and end points
    Point start = {0, 0};
    Point end = {9, 9};

    // Run BFS
    bfs(&g, start, end);

    return 0;
}