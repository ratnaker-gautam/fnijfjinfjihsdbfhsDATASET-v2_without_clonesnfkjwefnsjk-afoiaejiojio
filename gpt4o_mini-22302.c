//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX 10
#define INF INT_MAX

int grid[MAX][MAX] = {
    {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 1, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 0, 0, 0},
};

typedef struct {
    int row, col;
} Point;

typedef struct {
    Point point;
    int distance;
} Node;

Node queue[MAX * MAX];
int front = -1, rear = -1;

bool isEmpty() {
    return front == -1;
}

void enqueue(Point point, int dist) {
    if (rear == MAX * MAX - 1) {
        return;
    }
    if (isEmpty()) {
        front = rear = 0;
    } else {
        rear++;
    }
    queue[rear].point = point;
    queue[rear].distance = dist;
}

Node dequeue() {
    if (isEmpty()) {
        Node emptyNode = { { -1, -1 }, -1 };
        return emptyNode;
    }
    Node temp = queue[front];
    if (front == rear) {
        front = rear = -1; // Queue empty
    } else {
        front++;
    }
    return temp;
}

bool isValid(int row, int col) {
    return (row >= 0 && row < MAX && col >= 0 && col < MAX && grid[row][col] == 0);
}

int bfs(Point start, Point end) {
    int rowDirections[] = { -1, 1, 0, 0 };
    int colDirections[] = { 0, 0, -1, 1 };

    bool visited[MAX][MAX] = { false };
    visited[start.row][start.col] = true;

    enqueue(start, 0);

    while (!isEmpty()) {
        Node currentNode = dequeue();
        Point point = currentNode.point;

        if (point.row == end.row && point.col == end.col) {
            return currentNode.distance;
        }

        for (int i = 0; i < 4; i++) {
            int newRow = point.row + rowDirections[i];
            int newCol = point.col + colDirections[i];

            if (isValid(newRow, newCol) && !visited[newRow][newCol]) {
                visited[newRow][newCol] = true;
                Point newPoint = { newRow, newCol };
                enqueue(newPoint, currentNode.distance + 1);
            }
        }
    }

    return INF; // If there is no path
}

int main() {
    Point start = {0, 0};
    Point end = {9, 9};
    
    int distance = bfs(start, end);

    if (distance != INF) {
        printf("Shortest path from (%d, %d) to (%d, %d) is %d\n", 
                start.row, start.col, end.row, end.col, distance);
    } else {
        printf("No path exists from (%d, %d) to (%d, %d)\n", 
                start.row, start.col, end.row, end.col);
    }

    return 0;
}