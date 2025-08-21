//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define NODE_NUM 9
#define INF INT_MAX

typedef struct node {
    int x, y;
} Node;

Node maze[NODE_NUM] = {
    {0, 0}, {0, 1}, {0, 2},
    {1, 0}, {1, 1}, {1, 2},
    {2, 0}, {2, 1}, {2, 2}
};

int dist[NODE_NUM][NODE_NUM];

void init_dist() {
    for (int i = 0; i < NODE_NUM; i++) {
        for (int j = 0; j < NODE_NUM; j++) {
            dist[i][j] = INF;
        }
    }
}

void dijkstra(int start, int end) {
    int u, v;
    int min_dist = INF, second_min = INF;
    int sptSet[NODE_NUM];

    for (int i = 0; i < NODE_NUM; i++)
        dist[start][i] = 0;

    for (int count = 0; count < NODE_NUM - 1; count++) {
        min_dist = INF;
        u = -1;

        for (int i = 0; i < NODE_NUM; i++) {
            if (sptSet[i] == 0 && dist[start][i] <= min_dist) {
                min_dist = dist[start][i];
                u = i;
            }
        }

        sptSet[u] = 1;

        for (int v = 0; v < NODE_NUM; v++) {
            if (!sptSet[v] && dist[u][v] + dist[u][start] < dist[start][v]) {
                dist[start][v] = dist[u][v] + dist[u][start];
            }
        }
    }

    printf("Vertex \t Distance from Source\n");
    for (int i = 0; i < NODE_NUM; i++) {
        printf("%d \t %d\n", i, dist[start][i]);
    }
}

int main() {
    init_dist();
    dijkstra(0, 4);
    return 0;
}