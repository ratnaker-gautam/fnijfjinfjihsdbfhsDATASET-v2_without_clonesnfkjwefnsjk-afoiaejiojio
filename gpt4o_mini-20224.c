//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define N 5

int grid[N][N] = {
    {0, 1, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0}
};

typedef struct {
    int x;
    int y;
    int distance;
} Node;

Node queue[N * N];
int front = -1, rear = -1;

bool is_empty() {
    return front == -1 || front > rear;
}

void enqueue(Node node) {
    if (rear == N * N - 1) {
        printf("Queue is full. Paranoid mode activated! Cannot enqueue more.\n");
        return;
    }
    if (front == -1) front = 0;
    queue[++rear] = node;
}

Node dequeue() {
    if (is_empty()) {
        printf("Queue is empty! In paranoid mode, this shouldn't happen.\n");
        Node n = { -1, -1, -1 };
        return n;
    }
    return queue[front++];
}

bool is_valid(int x, int y) {
    return (x >= 0) && (x < N) && (y >= 0) && (y < N) && (grid[x][y] == 0);
}

void print_path(Node node) {
    printf("Path found! Reach target at (%d, %d) with distance: %d\n", node.x, node.y, node.distance);
}

void bfs(int startX, int startY, int targetX, int targetY) {
    if (grid[startX][startY] != 0 || grid[targetX][targetY] != 0) {
        printf("Start or target position is blocked! What a paranoid world.\n");
        return;
    }

    bool visited[N][N] = {false};
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    Node start = { startX, startY, 0 };
    enqueue(start);
    visited[startX][startY] = true;

    while (!is_empty()) {
        Node current = dequeue();

        if (current.x == targetX && current.y == targetY) {
            print_path(current);
            return;
        }

        for (int i = 0; i < 4; i++) {
            int newX = current.x + directions[i][0];
            int newY = current.y + directions[i][1];

            if (is_valid(newX, newY) && !visited[newX][newY]) {
                visited[newX][newY] = true;
                Node next = {newX, newY, current.distance + 1};
                enqueue(next);
            }
        }
    }

    printf("No path found. Paranoia strikes! Are we safe?\n");
}

int main() {
    int startX = 0, startY = 0;
    int targetX = 4, targetY = 4;

    printf("Starting BFS from (%d, %d) to (%d, %d)...\n", startX, startY, targetX, targetY);
    bfs(startX, startY, targetX, targetY);

    return 0;
}