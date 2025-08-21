//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 200
#define PI 3.14159265358979323846

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point p1;
    Point p2;
    double weight;
} Edge;

Edge edges[MAX_EDGES];
int num_edges = 0;

int add_edge(Point p1, Point p2, double weight) {
    if (num_edges >= MAX_EDGES) {
        return -1;
    }
    edges[num_edges].p1 = p1;
    edges[num_edges].p2 = p2;
    edges[num_edges].weight = weight;
    num_edges++;
    return 0;
}

int main() {
    srand(time(NULL));
    int num_nodes = rand() % MAX_NODES + 1;
    Point nodes[MAX_NODES];
    for (int i = 0; i < num_nodes; i++) {
        nodes[i].x = rand() % 1000;
        nodes[i].y = rand() % 1000;
    }
    for (int i = 0; i < num_nodes; i++) {
        for (int j = i + 1; j < num_nodes; j++) {
            double distance = sqrt(pow(nodes[i].x - nodes[j].x, 2) + pow(nodes[i].y - nodes[j].y, 2));
            double weight = 1 / distance;
            add_edge(nodes[i], nodes[j], weight);
        }
    }
    printf("Number of nodes: %d\n", num_nodes);
    printf("Number of edges: %d\n", num_edges);
    for (int i = 0; i < num_edges; i++) {
        printf("Edge %d: (%d, %d) -> (%d, %d), weight: %.2f\n", i, edges[i].p1.x, edges[i].p1.y, edges[i].p2.x, edges[i].p2.y, edges[i].weight);
    }
    return 0;
}