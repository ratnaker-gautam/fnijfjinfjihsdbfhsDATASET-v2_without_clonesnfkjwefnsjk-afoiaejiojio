//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define MAX_NODES 1000
#define MAX_EDGES 10000
#define INF INT_MAX

//Node structure
struct node {
    int id;
    int x;
    int y;
};

//Edge structure
struct edge {
    int src;
    int dest;
    int weight;
};

//Graph representation
struct node nodes[MAX_NODES];
struct edge edges[MAX_EDGES];
int num_nodes, num_edges;

//Dijkstra's algorithm
void dijkstra(int start_node) {
    int dist[MAX_NODES];
    int prev[MAX_NODES];

    //Initialize distances and previous nodes
    for (int i = 0; i < num_nodes; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }

    //Set distance of start node to 0
    dist[start_node] = 0;

    //Relax edges
    for (int i = 0; i < num_nodes - 1; i++) {
        for (int j = 0; j < num_edges; j++) {
            int u = edges[j].src;
            int v = edges[j].dest;
            int w = edges[j].weight;

            if (dist[u]!= INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
            }
        }
    }

    //Print shortest path
    printf("Shortest path from node %d:\n", start_node);
    int curr_node = start_node;

    while (curr_node!= -1) {
        printf("%d ", curr_node);
        curr_node = prev[curr_node];
    }

    printf("\n");
}

//Main function
int main() {
    srand(time(0));

    //Initialize graph
    num_nodes = 0;
    num_edges = 0;

    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        nodes[i].x = rand() % 1000;
        nodes[i].y = rand() % 1000;
    }

    for (int i = 0; i < MAX_EDGES; i++) {
        int src = rand() % num_nodes;
        int dest = rand() % num_nodes;

        if (src!= dest) {
            int weight = abs(nodes[src].x - nodes[dest].x) + abs(nodes[src].y - nodes[dest].y);

            edges[i].src = src;
            edges[i].dest = dest;
            edges[i].weight = weight;

            num_edges++;
        }
    }

    //Test Dijkstra's algorithm
    int start_node = rand() % num_nodes;
    dijkstra(start_node);

    return 0;
}