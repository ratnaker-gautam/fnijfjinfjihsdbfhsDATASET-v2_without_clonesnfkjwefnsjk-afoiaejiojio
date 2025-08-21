//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define N 5
#define TRUE 1
#define FALSE 0

#define PATH '1'
#define WALL '0'

char maze[N][N] = {
    {'1', '1', '1', '1', '1'},
    {'0', '0', '0', '1', '0'},
    {'1', '1', '1', '0', '1'},
    {'1', '0', '0', '0', '1'},
    {'1', '1', '1', '1', '1'}
};

int visited[N][N] = {0};

typedef struct {
    int x, y;
} Point;

int isSafe(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == PATH && !visited[x][y]);
}

void markVisited(int x, int y) {
    visited[x][y] = 1;
}

void unmarkVisited(int x, int y) {
    visited[x][y] = 0;
}

void printPath(Point *path, int index) {
    for (int i = 0; i <= index; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

void bfs(Point start, Point end) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process
        Point current;
        Point queue[N * N];
        int front = 0, rear = 0;
        queue[rear++] = start;

        while (front < rear) {
            current = queue[front++];
            markVisited(current.x, current.y);

            if (current.x == end.x && current.y == end.y) {
                printf("Path found by PID: %d\n", getpid());
                exit(0);
            }

            // Check all four possible directions
            int xMoves[4] = {0, 1, 0, -1};
            int yMoves[4] = {1, 0, -1, 0};

            for (int i = 0; i < 4; i++) {
                int newX = current.x + xMoves[i];
                int newY = current.y + yMoves[i];

                if (isSafe(newX, newY)) {
                    queue[rear++] = (Point){newX, newY};
                    markVisited(newX, newY);
                }
            }
        }
        printf("No path found by PID: %d\n", getpid());
        exit(1);
    } else {
        // Parent process waits for the child
        wait(NULL);
    }
}

int main() {
    Point start = {0, 0}; // Starting point (0,0)
    Point end = {4, 4};   // Ending point (4,4)

    printf("Starting BFS from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
    bfs(start, end);
    
    return 0;
}