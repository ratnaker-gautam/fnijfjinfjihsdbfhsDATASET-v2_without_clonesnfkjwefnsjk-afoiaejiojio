//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

int n, m, i, j, k, l, u, v, w, count = 0;
int graph[MAX][MAX], parent[MAX], rank[MAX];

void init() {
    memset(graph, 0, sizeof(graph));
    memset(parent, -1, sizeof(parent));
    memset(rank, 0, sizeof(rank));
}

int find(int x) {
    if (parent[x] == -1)
        return x;
    else
        return parent[x] = find(parent[x]);
}

void merge(int x, int y) {
    int i, j;
    i = find(x);
    j = find(y);
    if (rank[i] > rank[j])
        parent[j] = i;
    else
        parent[i] = j;
    if (rank[i] == rank[j])
        rank[j]++;
}

void kruskal() {
    int i, j, min = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (graph[i][j] && find(i)!= find(j)) {
                if (min == 0 || graph[min][2] > graph[i][j]) {
                    min = i;
                }
            }
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (graph[i][j] && find(i)!= find(j)) {
                if (graph[i][j] == graph[min][2]) {
                    merge(i, j);
                    count++;
                }
            }
        }
    }
}

int main() {
    int e, a, b, c;
    scanf("%d%d", &n, &m);
    init();
    for (e = 0; e < m; e++) {
        scanf("%d%d%d", &a, &b, &c);
        graph[a][b] = c;
        graph[b][a] = c;
    }
    kruskal();
    printf("Minimum Spanning Tree has %d edges\n", count);
    return 0;
}