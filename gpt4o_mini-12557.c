//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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
    bool visited[MAX][MAX];
    Point parent[MAX][MAX];
    int rows;
    int cols;
} Pathfinding;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = 0;
    q->rear = 0;
    return q;
}

bool isQueueEmpty(Queue* q) {
    return q->front == q->rear;
}

void enqueue(Queue* q, Point p) {
    if (q->rear < MAX * MAX) {
        q->points[q->rear++] = p;
    }
}

Point dequeue(Queue* q) {
    if (!isQueueEmpty(q)) {
        return q->points[q->front++];
    }
}

bool isValid(int x, int y, Pathfinding* pf) {
    return (x >= 0 && x < pf->rows && y >= 0 && y < pf->cols && 
            pf->grid[x][y] == 0 && !pf->visited[x][y]);
}

void bfs(Pathfinding* pf, Point start, Point end) {
    Queue* q = createQueue();
    enqueue(q, start);
    pf->visited[start.x][start.y] = true;

    while (!isQueueEmpty(q)) {
        Point p = dequeue(q);

        if (p.x == end.x && p.y == end.y) {
            printf("Path found: \n");
            Point current = end;
            while (current.x != start.x || current.y != start.y) {
                printf("(%d, %d) <- ", current.x, current.y);
                current = pf->parent[current.x][current.y];
            }
            printf("(%d, %d)\n", start.x, start.y);
            free(q);
            return;
        }

        int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
        for (int i = 0; i < 4; i++) {
            int newX = p.x + directions[i][0];
            int newY = p.y + directions[i][1];

            if (isValid(newX, newY, pf)) {
                pf->visited[newX][newY] = true;
                pf->parent[newX][newY] = p;
                Point newPoint = {newX, newY};
                enqueue(q, newPoint);
            }
        }
    }
    printf("No path found from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
    free(q);
}

void initializePathfinding(Pathfinding* pf, int rows, int cols) {
    pf->rows = rows;
    pf->cols = cols;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            pf->grid[i][j] = 0; // 0 means open cell
            pf->visited[i][j] = false;
            pf->parent[i][j] = (Point){-1, -1};
        }
    }
}

void printGrid(Pathfinding* pf) {
    for (int i = 0; i < pf->rows; i++) {
        for (int j = 0; j < pf->cols; j++) {
            printf("%d ", pf->grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Pathfinding pf;
    initializePathfinding(&pf, 5, 5);
    // Sample obstacles
    pf.grid[1][0] = 1; pf.grid[1][1] = 1; pf.grid[1][2] = 1; // Block row 1
    pf.grid[3][2] = 1; // Block an obstacle

    printf("Initial Grid:\n");
    printGrid(&pf);

    Point start = {0, 0};
    Point end = {4, 4};

    bfs(&pf, start, end);

    return 0;
}