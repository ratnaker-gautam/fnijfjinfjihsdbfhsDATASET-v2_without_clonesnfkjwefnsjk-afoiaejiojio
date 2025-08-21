//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 100

int graph[MAX][MAX];
int visited[MAX][MAX] = {0};

void *bfs(void *arg) {
    int start_row = *(int*)arg;
    int start_col = 0;
    int end_row = 0;
    int end_col = 0;

    for (int i = 0; i < MAX; i++) {
        if (graph[start_row][i] == 1) {
            end_row = i;
            break;
        }
    }

    for (int j = 0; j < MAX; j++) {
        if (graph[j][end_row] == 1) {
            end_col = j;
            break;
        }
    }

    int q[MAX*MAX];
    int front = 0, rear = 0;

    visited[start_row][start_col] = 1;
    q[rear++] = start_row*MAX + start_col;

    while (front!= rear) {
        int u = q[front++];

        int row = u/MAX;
        int col = u%MAX;

        if (row == end_row && col == end_col) {
            printf("Path found!\n");
            return NULL;
        }

        if (row < 0 || row >= MAX || col < 0 || col >= MAX)
            continue;

        if (graph[row][col] == 1 && visited[row][col] == 0) {
            visited[row][col] = 1;
            q[rear++] = row*MAX + col;
        }
    }

    printf("No path found.\n");
    return NULL;
}

int main() {
    int graph[MAX][MAX] = {{0, 1, 0, 0, 0},
                        {1, 0, 1, 0, 0},
                        {0, 1, 0, 1, 0},
                        {0, 0, 1, 0, 1},
                        {0, 0, 0, 1, 0}};

    pthread_t threads[MAX*MAX];

    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            if (graph[i][j] == 1) {
                pthread_create(&threads[i*MAX+j], NULL, bfs, &i);
            }
        }
    }

    for (int i = 0; i < MAX*MAX; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}