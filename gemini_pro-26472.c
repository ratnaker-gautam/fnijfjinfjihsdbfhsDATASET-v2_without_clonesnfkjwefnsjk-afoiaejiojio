//GEMINI-pro DATASET v1.0 Category: Graph representation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_NODES 100
#define MAX_EDGES 1000

typedef struct {
    int id;
    char name[32];
    int x, y;
} Player;

typedef struct {
    int id;
    int src, dst;
    int weight;
} Edge;

typedef struct {
    int num_players;
    Player players[MAX_PLAYERS];

    int num_nodes;
    int nodes[MAX_NODES];

    int num_edges;
    Edge edges[MAX_EDGES];
} Graph;

Graph graph;

void init_graph() {
    graph.num_players = 0;
    graph.num_nodes = 0;
    graph.num_edges = 0;
}

void add_player(Player player) {
    if (graph.num_players < MAX_PLAYERS) {
        graph.players[graph.num_players++] = player;
    }
}

void add_node(int node) {
    if (graph.num_nodes < MAX_NODES) {
        graph.nodes[graph.num_nodes++] = node;
    }
}

void add_edge(Edge edge) {
    if (graph.num_edges < MAX_EDGES) {
        graph.edges[graph.num_edges++] = edge;
    }
}

void print_graph() {
    int i;

    printf("Players:\n");
    for (i = 0; i < graph.num_players; i++) {
        printf("  - %d: %s (%d, %d)\n", graph.players[i].id, graph.players[i].name, graph.players[i].x, graph.players[i].y);
    }

    printf("Nodes:\n");
    for (i = 0; i < graph.num_nodes; i++) {
        printf("  - %d\n", graph.nodes[i]);
    }

    printf("Edges:\n");
    for (i = 0; i < graph.num_edges; i++) {
        printf("  - %d: %d -> %d (%d)\n", graph.edges[i].id, graph.edges[i].src, graph.edges[i].dst, graph.edges[i].weight);
    }
}

int main() {
    Player player1 = { .id = 1, .name = "Player 1", .x = 0, .y = 0 };
    Player player2 = { .id = 2, .name = "Player 2", .x = 100, .y = 100 };
    Edge edge1 = { .id = 1, .src = 1, .dst = 2, .weight = 10 };

    init_graph();
    add_player(player1);
    add_player(player2);
    add_node(1);
    add_node(2);
    add_edge(edge1);
    print_graph();

    return 0;
}