//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define V 9
#define MAX_COLOR 7
#define INF INT_MAX

int graph[V][V] = { 
    {0, 4, 3, 0, 0, 0, 0, 0, 0}, 
    {4, 0, 7, 0, 1, 0, 0, 0, 0}, 
    {3, 7, 0, 4, 0, 6, 0, 0, 0}, 
    {0, 0, 4, 0, 5, 0, 1, 0, 0}, 
    {0, 1, 0, 5, 0, 0, 0, 0, 0}, 
    {0, 0, 6, 0, 0, 2, 0, 0, 0}, 
    {0, 0, 0, 1, 0, 0, 5, 0, 0}, 
    {0, 0, 0, 0, 0, 0, 0, 6, 0}, 
    {0, 0, 0, 0, 0, 0, 0, 0, 4} 
};

int n, m, i, j, u, v, w, count, max_degree = 0, min_color = INF;
int degree[V], parent[V], color[V], time_stamp[V], spt[V];

void init() {
    for(i = 0; i < V; i++) {
        degree[i] = 0;
        parent[i] = -1;
        color[i] = 0;
        time_stamp[i] = 0;
        spt[i] = 0;
    }
    max_degree = 0;
    for(i = 0; i < V; i++) {
        degree[i] = 0;
        for(j = 0; j < V; j++) {
            if(graph[i][j]) {
                degree[i]++;
                if(degree[i] > max_degree) {
                    max_degree = degree[i];
                }
            }
        }
    }
}

void dfs(int u) {
    spt[u] = ++time_stamp[u];
    int v;
    for(v = 0; v < V; v++) {
        if(graph[u][v] && spt[v] == 0 && (parent[u]!= v || color[u]!= color[v])) {
            parent[v] = u;
            color[v] = color[u] + 1;
            dfs(v);
        }
    }
}

void bfs() {
    int u, v;
    for(u = 0; u < V; u++) {
        if(degree[u] == max_degree) {
            dfs(u);
        }
    }
}

int main() {
    init();
    bfs();
    printf("Vertex\tColor\n");
    for(i = 0; i < V; i++) {
        printf("%d\t%d\n", i, color[i]);
    }
    return 0;
}