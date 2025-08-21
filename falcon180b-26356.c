//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <limits.h>
#include <float.h>
#include <locale.h>

#define MAX_VERTEX 1000
#define INF 999999
#define EPS 1e-8
#define PI 3.14159265358979323846
#define MAX_V 26
#define MAX_E 20000

typedef struct {
    int u, v, w;
} Edge;

int n, m, s, t, cnt_v, cnt_e;
int dis[MAX_V], pre[MAX_V], vis[MAX_V];
Edge edge[MAX_E];

void init() {
    for (int i = 0; i < MAX_V; i++) dis[i] = INF, pre[i] = -1, vis[i] = 0;
    cnt_v = cnt_e = 0;
}

void add_edge(int u, int v, int w) {
    edge[cnt_e] = (Edge){u, v, w};
    cnt_e++;
}

int spfa(int start, int end) {
    int q[MAX_V], front = 0, rear = 0;
    q[rear++] = start;
    dis[start] = 0;
    while (front < rear) {
        int u = q[front++];
        for (int i = 0; i < cnt_e; i++) {
            int v = edge[i].v;
            int w = edge[i].w;
            if (dis[u] + w < dis[v]) {
                dis[v] = dis[u] + w;
                if (!vis[v]) {
                    q[rear++] = v;
                }
            }
        }
    }
    return dis[end];
}

int main() {
    init();
    int a, b, c;
    scanf("%d%d%d%d", &n, &m, &s, &t);
    for (int i = 0; i < m; i++) {
        scanf("%d%d%d", &a, &b, &c);
        add_edge(a, b, c);
    }
    printf("%d\n", spfa(s, t));
    return 0;
}