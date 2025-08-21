//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 20

typedef struct Knight {
    int id;
    char name[50];
} Knight;

typedef struct Graph {
    int adjMatrix[MAX_VERTICES][MAX_VERTICES];
    int numVertices;
    Knight knights[MAX_VERTICES];
} Graph;

void initializeGraph(Graph* g, int numKnights);
void addKnight(Graph* g, int id, const char* name);
void addEdge(Graph* g, int src, int dest);
void displayGraph(Graph* g);
void depthFirstSearch(Graph* g, int visited[], int vertex);
void startDuel(Graph* g, int knightId);

int main() {
    Graph kingdom;
    initializeGraph(&kingdom, 5);
    
    addKnight(&kingdom, 0, "Sir Lancelot");
    addKnight(&kingdom, 1, "Sir Gawain");
    addKnight(&kingdom, 2, "Sir Bedivere");
    addKnight(&kingdom, 3, "Sir Tristan");
    addKnight(&kingdom, 4, "Sir Galahad");
    
    addEdge(&kingdom, 0, 1);
    addEdge(&kingdom, 1, 2);
    addEdge(&kingdom, 2, 3);
    addEdge(&kingdom, 3, 4);
    addEdge(&kingdom, 4, 0);
    
    printf("The kingdom's knight graph:\n");
    displayGraph(&kingdom);
    
    printf("\nUnfolding the great duel:\n");
    startDuel(&kingdom, 0); // starting from Sir Lancelot

    return 0;
}

void initializeGraph(Graph* g, int numKnights) {
    g->numVertices = numKnights;
    for (int i = 0; i < numKnights; i++) {
        g->knights[i].id = i;
        g->adjMatrix[i][i] = 0; // no self-loops
        for (int j = 0; j < numKnights; j++) {
            g->adjMatrix[i][j] = 0; // no edges
        }
    }
}

void addKnight(Graph* g, int id, const char* name) {
    if (id >= 0 && id < g->numVertices) {
        strcpy(g->knights[id].name, name);
    }
}

void addEdge(Graph* g, int src, int dest) {
    if (src >= 0 && src < g->numVertices && dest >= 0 && dest < g->numVertices) {
        g->adjMatrix[src][dest] = 1; // connect the knights
    }
}

void displayGraph(Graph* g) {
    printf("     ");
    for (int i = 0; i < g->numVertices; i++) {
        printf("%s\t", g->knights[i].name);
    }
    printf("\n");

    for (int i = 0; i < g->numVertices; i++) {
        printf("%s\t", g->knights[i].name);
        for (int j = 0; j < g->numVertices; j++) {
            printf("%d\t", g->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

void depthFirstSearch(Graph* g, int visited[], int vertex) {
    visited[vertex] = 1;
    printf("Knights duel: %s\n", g->knights[vertex].name);

    for (int i = 0; i < g->numVertices; i++) {
        if (g->adjMatrix[vertex][i] == 1 && !visited[i]) {
            depthFirstSearch(g, visited, i);
        }
    }
}

void startDuel(Graph* g, int knightId) {
    int visited[MAX_VERTICES] = {0};
    depthFirstSearch(g, visited, knightId);
}