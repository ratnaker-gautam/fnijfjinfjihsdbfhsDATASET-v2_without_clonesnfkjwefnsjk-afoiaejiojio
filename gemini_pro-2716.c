//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define INF 1000000000

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);

    int adj[n + 1][n + 1];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            adj[i][j] = INF;
        }
    }

    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        adj[u][v] = w;
        adj[v][u] = w;
    }

    int dist[n + 1];
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
    }

    dist[1] = 0;
    int visited[n + 1];
    for (int i = 1; i <= n; i++) {
        visited[i] = 0;
    }

    for (int i = 1; i <= n; i++) {
        int min = INF, min_node;
        for (int j = 1; j <= n; j++) {
            if (visited[j] == 0 && dist[j] < min) {
                min = dist[j];
                min_node = j;
            }
        }

        visited[min_node] = 1;

        for (int j = 1; j <= n; j++) {
            if (adj[min_node][j] != INF && visited[j] == 0) {
                if (dist[min_node] + adj[min_node][j] < dist[j]) {
                    dist[j] = dist[min_node] + adj[min_node][j];
                }
            }
        }
    }

    int mst = 0;
    for (int i = 2; i <= n; i++) {
        if (dist[i] != INF) {
            mst += dist[i];
        }
    }

    if (mst <= k) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }

    return 0;
}