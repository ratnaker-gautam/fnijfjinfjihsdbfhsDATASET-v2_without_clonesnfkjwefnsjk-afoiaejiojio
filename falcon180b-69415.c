//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000

typedef struct {
    int to;
    int cost;
    int next;
} Edge;

Edge edges[MAX_EDGES];
int num_edges;

typedef struct {
    int visited;
    int distance;
    int parent;
} Node;

Node nodes[MAX_NODES];

void add_edge(int from, int to, int cost) {
    Edge e = {to, cost, num_edges};
    edges[num_edges++] = e;
    Edge e2 = {from, cost, num_edges - 1};
    edges[num_edges++] = e2;
}

void dijkstra(int start) {
    memset(nodes, 0, sizeof(nodes));
    nodes[start].visited = 1;
    nodes[start].distance = 0;
    int count = 0;
    while (count < num_edges) {
        Edge e = edges[count++];
        int to = e.to;
        if (!nodes[to].visited) {
            int new_distance = nodes[start].distance + e.cost;
            if (new_distance < nodes[to].distance) {
                nodes[to].visited = 1;
                nodes[to].distance = new_distance;
                nodes[to].parent = start;
            }
        }
    }
}

void print_path(int end) {
    int node = end;
    while (node!= -1) {
        printf("%d ", node);
        node = nodes[node].parent;
    }
}

int main() {
    add_edge(0, 1, 3);
    add_edge(0, 2, 5);
    add_edge(1, 2, 1);
    add_edge(2, 3, 2);
    add_edge(2, 4, 4);
    add_edge(3, 4, 1);
    add_edge(3, 5, 6);
    add_edge(4, 5, 2);

    int start = 0;
    int end = 5;

    dijkstra(start);

    printf("Shortest path: ");
    print_path(end);

    return 0;
}