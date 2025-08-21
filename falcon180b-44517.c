//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX 10000
#define MAX_EDGE 200000
#define INF 0x3f3f3f3f

typedef struct {
    int to, cost, next;
} Edge;

Edge edge[MAX_EDGE];
int head[MAX_VERTEX];
int dis[MAX_VERTEX];

void add_edge(int u, int v, int c) {
    edge[++head[u]].to = v;
    edge[head[u]].cost = c;
    edge[head[u]].next = head[v];
    head[v] = head[u];
}

void dijkstra(int s) {
    memset(dis, INF, sizeof(dis));
    dis[s] = 0;

    for (int i = 0; i < MAX_VERTEX - 1; i++) {
        for (int j = head[s]; j!= -1; j = edge[j].next) {
            int v = edge[j].to;
            int c = edge[j].cost;

            if (dis[s] + c < dis[v]) {
                dis[v] = dis[s] + c;
            }
        }
    }
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    for (int i = 0; i < m; i++) {
        int u, v, c;
        scanf("%d %d %d", &u, &v, &c);
        add_edge(u, v, c);
    }

    int s, t;
    scanf("%d %d", &s, &t);

    dijkstra(s);

    printf("%d\n", dis[t]);

    return 0;
}