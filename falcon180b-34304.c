//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define MAXN 100000
#define MAXM 100000

int n, m, q;
int capacity[MAXM], cost[MAXM];
int parent[MAXM];

void init() {
    for (int i = 0; i < MAXM; i++) {
        parent[i] = -1;
    }
}

int find(int x) {
    if (parent[x] == -1) {
        return x;
    } else {
        return parent[x] = find(parent[x]);
    }
}

void merge(int x, int y) {
    int rootx = find(x);
    int rooty = find(y);

    if (rootx!= rooty) {
        if (capacity[rootx] > capacity[rooty]) {
            parent[rooty] = rootx;
        } else {
            parent[rootx] = rooty;
        }
    }
}

bool compare(const void *a, const void *b) {
    int *x = (int *)a;
    int *y = (int *)b;

    return (*x > *y);
}

void kruskal() {
    int count = 0;
    qsort(cost, m, sizeof(int), compare);

    for (int i = 0; i < m; i++) {
        int u = find(cost[i] >> 16);
        int v = find(cost[i] & 0xffff);

        if (u!= v) {
            merge(u, v);
            count++;
        }
    }

    printf("Minimum Spanning Tree has %d edges\n", count);
}

int main() {
    init();

    printf("Enter the number of nodes and edges: ");
    scanf("%d%d", &n, &m);

    printf("Enter the edges with their capacities and costs:\n");

    for (int i = 0; i < m; i++) {
        int u, v, c, w;
        scanf("%d%d%d%d", &u, &v, &c, &w);

        cost[i] = (c << 16) | w;
    }

    kruskal();

    return 0;
}