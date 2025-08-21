//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: satisfied
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define V 9
#define E 8

int graph[V][V];
int visited[V];
int parent[V];

void create_graph();
void print_graph();
void dfs(int v, int visited[], int parent[]);

int main() {
    int i, j, k;
    create_graph();
    print_graph();
    printf("\n");
    dfs(0, visited, parent);
    return 0;
}

void create_graph() {
    int i, j, k;
    for(i=0; i<V; i++) {
        for(j=0; j<V; j++) {
            graph[i][j] = 0;
        }
    }
    for(i=0; i<E; i++) {
        printf("Enter edge %d (u v): ", i+1);
        scanf("%d %d", &k, &j);
        graph[k][j] = 1;
    }
}

void print_graph() {
    int i, j;
    printf("\n");
    for(i=0; i<V; i++) {
        for(j=0; j<V; j++) {
            if(graph[i][j] == 1) {
                printf("%d ", j);
            }
        }
        printf("\n");
    }
}

void dfs(int v, int visited[], int parent[]) {
    visited[v] = 1;
    printf("%d ", v);
    int i;
    for(i=0; i<V; i++) {
        if(graph[v][i] == 1 && visited[i] == 0) {
            parent[i] = v;
            dfs(i, visited, parent);
        }
    }
}