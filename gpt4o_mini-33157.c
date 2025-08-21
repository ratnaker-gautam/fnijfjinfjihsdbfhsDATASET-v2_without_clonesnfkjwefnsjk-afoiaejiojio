//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 100
#define MAX_EDGE_WEIGHT 100

typedef struct {
    char name[50];
} Character;

typedef struct {
    int adj[MAX_VERTICES][MAX_VERTICES]; // adjacency matrix
    int vertex_count;
    Character vertices[MAX_VERTICES];
} Graph;

void init_graph(Graph* g) {
    g->vertex_count = 0;
    for (int i = 0; i < MAX_VERTICES; i++)
        for (int j = 0; j < MAX_VERTICES; j++)
            g->adj[i][j] = 0;
}

void add_vertex(Graph* g, char* name) {
    if (g->vertex_count < MAX_VERTICES) {
        strcpy(g->vertices[g->vertex_count].name, name);
        g->vertex_count++;
    } else {
        printf("Vertex limit reached!\n");
    }
}

void add_edge(Graph* g, int start, int end, int weight) {
    if (start >= 0 && start < g->vertex_count && 
        end >= 0 && end < g->vertex_count && 
        weight > 0 && weight <= MAX_EDGE_WEIGHT) {
        g->adj[start][end] = weight;
        g->adj[end][start] = weight; // undirected graph
    } else {
        printf("Invalid edge parameters!\n");
    }
}

void display_graph(Graph* g) {
    printf("Graph representation:\n");
    for (int i = 0; i < g->vertex_count; i++) {
        printf("%s: ", g->vertices[i].name);
        for (int j = 0; j < g->vertex_count; j++) {
            if (g->adj[i][j] != 0) {
                printf(" -> %s (%d)", g->vertices[j].name, g->adj[i][j]);
            }
        }
        printf("\n");
    }
}

void romance_between(Graph* g, int romeo, int juliet) {
    printf("\nIn fair Verona, where we lay our scene:\n");
    printf("%s meets %s amidst the moonlit streets.\n", g->vertices[romeo].name, g->vertices[juliet].name);
    
    if (g->adj[romeo][juliet] > 0) {
        printf("Their hearts entwined, with love's sweet weight of %d.\n", g->adj[romeo][juliet]);
    } else {
        printf("Alas, their paths do not yet cross, as fate would not allow.\n");
    }
}

int main() {
    Graph g;
    init_graph(&g);

    add_vertex(&g, "Romeo");
    add_vertex(&g, "Juliet");
    add_vertex(&g, "Mercutio");
    add_vertex(&g, "Tybalt");

    add_edge(&g, 0, 1, 5); // Romeo to Juliet
    add_edge(&g, 0, 2, 3); // Romeo to Mercutio
    add_edge(&g, 1, 3, 2); // Juliet to Tybalt
    add_edge(&g, 2, 3, 4); // Mercutio to Tybalt

    display_graph(&g);

    // Playing out the scene of love
    romance_between(&g, 0, 1); // Romeo and Juliet's graph connection

    return 0;
}