//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int graph[MAX][MAX];
int visited[MAX][MAX] = {0};
int path[MAX][MAX] = {0};
int q[MAX*MAX];
int front = 0;
int rear = 0;
int count = 0;

void bfs(int start, int goal) {
    int i, j, k, u, v;
    int x = start / 10;
    int y = start % 10;
    int xx = goal / 10;
    int yy = goal % 10;
    int dir[8] = {0, 1, 0, -1, 1, 1, -1, -1};

    visited[x][y] = 1;
    q[rear++] = start;

    while (front < rear) {
        u = q[front++];
        for (k = 0; k < 8; k++) {
            v = u + dir[k];
            if (v >= 0 && v < MAX * MAX && graph[v / 10][v % 10] == 1 &&!visited[v / 10][v % 10]) {
                visited[v / 10][v % 10] = 1;
                q[rear++] = v;
                path[v / 10][v % 10] = u;
            }
        }
    }

    if (visited[xx][yy] == 1) {
        printf("Path from (%d,%d) to (%d,%d):\n", start, start, goal, goal);
        int p = goal;
        while (p!= start) {
            printf("%d ", p);
            int q = path[p / 10][p % 10];
            p = q;
        }
        printf("\n");
    } else {
        printf("No path found.\n");
    }
}

int main() {
    int m, n, start, goal;

    printf("Enter the number of nodes: ");
    scanf("%d", &m);
    printf("Enter the number of edges: ");
    scanf("%d", &n);

    printf("Enter the edges:\n");
    for (int i = 0; i < n; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        graph[u][v] = 1;
    }

    printf("Enter the start node: ");
    scanf("%d", &start);
    printf("Enter the goal node: ");
    scanf("%d", &goal);

    bfs(start, goal);

    return 0;
}