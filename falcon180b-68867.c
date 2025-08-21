//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_EDGES 200

struct Node {
    int id;
    int x, y;
    int parent;
    int distance;
    int visited;
};

struct Edge {
    int from;
    int to;
    int weight;
};

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void generate_nodes(struct Node* nodes) {
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        nodes[i].x = rand_int(0, MAX_EDGES);
        nodes[i].y = rand_int(0, MAX_EDGES);
        nodes[i].parent = -1;
        nodes[i].distance = -1;
        nodes[i].visited = 0;
    }
}

void generate_edges(struct Edge* edges) {
    for (int i = 0; i < MAX_EDGES; i++) {
        int from = rand_int(0, MAX_NODES - 1);
        int to = rand_int(0, MAX_NODES - 1);
        if (from!= to) {
            edges[i].from = from;
            edges[i].to = to;
            edges[i].weight = rand_int(1, MAX_EDGES);
        }
    }
}

void dijkstra(struct Node* nodes, struct Edge* edges, int start_node) {
    int min_distance = MAX_EDGES;
    int curr_node = start_node;
    while (min_distance > 0) {
        int min_dist_node = -1;
        for (int i = 0; i < MAX_NODES; i++) {
            if (!nodes[i].visited && nodes[i].distance <= min_distance) {
                min_dist_node = i;
                min_distance = nodes[i].distance;
            }
        }
        if (min_dist_node == -1) break;
        nodes[min_dist_node].visited = 1;
        curr_node = min_dist_node;
        for (int j = 0; j < MAX_EDGES; j++) {
            if (edges[j].from == curr_node &&!nodes[edges[j].to].visited) {
                int new_distance = nodes[curr_node].distance + edges[j].weight;
                if (new_distance < nodes[edges[j].to].distance) {
                    nodes[edges[j].to].distance = new_distance;
                    nodes[edges[j].to].parent = curr_node;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    struct Node nodes[MAX_NODES];
    struct Edge edges[MAX_EDGES];
    generate_nodes(nodes);
    generate_edges(edges);
    int start_node = rand_int(0, MAX_NODES - 1);
    dijkstra(nodes, edges, start_node);
    int end_node = rand_int(0, MAX_NODES - 1);
    int path_length = 0;
    int curr_node = end_node;
    while (curr_node!= -1) {
        path_length++;
        curr_node = nodes[curr_node].parent;
    }
    printf("Shortest path length: %d\n", path_length);
    return 0;
}