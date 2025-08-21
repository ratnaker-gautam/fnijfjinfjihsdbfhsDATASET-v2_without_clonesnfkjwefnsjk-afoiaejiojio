//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_EDGES 200
#define INF 9999

struct Edge {
    int u, v, weight;
};

struct Graph {
    int n;
    struct Edge edges[MAX_EDGES];
};

void addEdge(struct Graph* graph, int u, int v, int weight) {
    graph->edges[graph->n].u = u;
    graph->edges[graph->n].v = v;
    graph->edges[graph->n].weight = weight;
    graph->n++;
}

void dijkstra(struct Graph* graph, int start) {
    int i, j, k, u, v;
    int dist[MAX_VERTICES];
    int visited[MAX_VERTICES];

    for(i=0; i<graph->n; i++)
        dist[i] = INF;

    dist[start] = 0;

    for(i=0; i<graph->n-1; i++) {
        for(j=0; j<graph->n; j++) {
            for(k=0; k<graph->n; k++) {
                if(dist[j]!= INF && dist[j]+graph->edges[k].weight < dist[k]) {
                    dist[k] = dist[j] + graph->edges[k].weight;
                }
            }
        }
    }

    printf("Vertex\t Distance from Source\n");
    for(i=0; i<graph->n; i++) {
        printf("%d \t %d\n", i, dist[i]);
    }
}

int main() {
    struct Graph graph;
    graph.n = 0;

    addEdge(&graph, 0, 1, 4);
    addEdge(&graph, 0, 7, 8);
    addEdge(&graph, 1, 2, 8);
    addEdge(&graph, 1, 7, 11);
    addEdge(&graph, 2, 3, 7);
    addEdge(&graph, 2, 5, 4);
    addEdge(&graph, 2, 8, 2);
    addEdge(&graph, 3, 4, 9);
    addEdge(&graph, 3, 5, 14);
    addEdge(&graph, 4, 5, 10);
    addEdge(&graph, 5, 6, 2);
    addEdge(&graph, 6, 7, 1);
    addEdge(&graph, 6, 8, 6);
    addEdge(&graph, 7, 8, 7);

    int start = 0;

    dijkstra(&graph, start);

    return 0;
}