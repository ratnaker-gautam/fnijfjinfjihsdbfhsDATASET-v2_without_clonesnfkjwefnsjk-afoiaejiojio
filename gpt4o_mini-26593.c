//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 20

typedef struct Knight {
    char name[50];
} Knight;

typedef struct Graph {
    int adjacencyMatrix[MAX_NODES][MAX_NODES];
    Knight knights[MAX_NODES];
    int numKnights;
} Graph;

void initializeGraph(Graph *g) {
    g->numKnights = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        for (int j = 0; j < MAX_NODES; j++) {
            g->adjacencyMatrix[i][j] = 0; // No edges initially
        }
    }
}

void addKnight(Graph *g, const char *name) {
    if (g->numKnights < MAX_NODES) {
        strcpy(g->knights[g->numKnights].name, name);
        g->numKnights++;
    } else {
        printf("The realm cannot hold more knights!\n");
    }
}

void addFriendship(Graph *g, int knightIndex1, int knightIndex2) {
    if (knightIndex1 < g->numKnights && knightIndex2 < g->numKnights) {
        g->adjacencyMatrix[knightIndex1][knightIndex2] = 1;
        g->adjacencyMatrix[knightIndex2][knightIndex1] = 1; // Friendship is mutual
        printf("%s and %s are now blood brothers!\n", g->knights[knightIndex1].name, g->knights[knightIndex2].name);
    } else {
        printf("One of the knights does not exist in the realm!\n");
    }
}

void displayGraph(const Graph *g) {
    printf("\nThe realm of knights and their alliances:\n");
    for (int i = 0; i < g->numKnights; i++) {
        printf("%s is allied with: ", g->knights[i].name);
        for (int j = 0; j < g->numKnights; j++) {
            if (g->adjacencyMatrix[i][j] == 1) {
                printf("%s ", g->knights[j].name);
            }
        }
        printf("\n");
    }
}

void removeFriendship(Graph *g, int knightIndex1, int knightIndex2) {
    if (knightIndex1 < g->numKnights && knightIndex2 < g->numKnights) {
        g->adjacencyMatrix[knightIndex1][knightIndex2] = 0;
        g->adjacencyMatrix[knightIndex2][knightIndex1] = 0; // Friendship removed
        printf("%s and %s have severed their bonds of knighthood!\n", g->knights[knightIndex1].name, g->knights[knightIndex2].name);
    } else {
        printf("One of the knights does not exist in the realm!\n");
    }
}

int main() {
    Graph kingdom;
    initializeGraph(&kingdom);

    addKnight(&kingdom, "Sir Lancelot");
    addKnight(&kingdom, "Sir Gawain");
    addKnight(&kingdom, "Sir Bedivere");
    addKnight(&kingdom, "Lady Guinevere");
    
    addFriendship(&kingdom, 0, 1); // Lancelot and Gawain
    addFriendship(&kingdom, 1, 2); // Gawain and Bedivere
    addFriendship(&kingdom, 0, 3); // Lancelot and Guinevere

    displayGraph(&kingdom);

    removeFriendship(&kingdom, 0, 3); // Lancelot and Guinevere
    displayGraph(&kingdom);

    return 0;
}