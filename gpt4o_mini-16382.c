//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARACTERS 10
#define INF 99999

typedef struct {
    char name[50];
    int degree;
} Character;

typedef struct {
    Character characters[MAX_CHARACTERS];
    int adjacencyMatrix[MAX_CHARACTERS][MAX_CHARACTERS];
    int numCharacters;
} Graph;

void initGraph(Graph* graph) {
    graph->numCharacters = 0;
    for (int i = 0; i < MAX_CHARACTERS; i++) {
        graph->characters[i].degree = 0;
        for (int j = 0; j < MAX_CHARACTERS; j++) {
            graph->adjacencyMatrix[i][j] = 0; // No connections initially
        }
    }
}

void addCharacter(Graph* graph, char* name) {
    if (graph->numCharacters < MAX_CHARACTERS) {
        strcpy(graph->characters[graph->numCharacters].name, name);
        graph->numCharacters++;
    }
}

void addConnection(Graph* graph, char* name1, char* name2) {
    int index1 = -1, index2 = -1;

    for (int i = 0; i < graph->numCharacters; i++) {
        if (strcmp(graph->characters[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(graph->characters[i].name, name2) == 0) {
            index2 = i;
        }
    }

    if (index1 != -1 && index2 != -1) {
        graph->adjacencyMatrix[index1][index2] = 1;
        graph->adjacencyMatrix[index2][index1] = 1; // Undirected graph
        graph->characters[index1].degree++;
        graph->characters[index2].degree++;
    }
}

void printGraph(Graph* graph) {
    printf("Graph of Relationships in Romeo and Juliet:\n");
    for (int i = 0; i < graph->numCharacters; i++) {
        printf("%s (Degree: %d) is connected to: ", graph->characters[i].name, graph->characters[i].degree);
        for (int j = 0; j < graph->numCharacters; j++) {
            if (graph->adjacencyMatrix[i][j] == 1) {
                printf("%s ", graph->characters[j].name);
            }
        }
        printf("\n");
    }
}

void freeGraph(Graph* graph) {
    // No dynamic memory allocation to free in this case
}

int main() {
    Graph veronaGraph;
    initGraph(&veronaGraph);

    // Adding characters to the graph
    addCharacter(&veronaGraph, "Romeo");
    addCharacter(&veronaGraph, "Juliet");
    addCharacter(&veronaGraph, "Mercutio");
    addCharacter(&veronaGraph, "Tybalt");
    addCharacter(&veronaGraph, "Benvolio");
    addCharacter(&veronaGraph, "Nurse");
    addCharacter(&veronaGraph, "Paris");
    addCharacter(&veronaGraph, "Lord Capulet");
    addCharacter(&veronaGraph, "Lady Capulet");
    addCharacter(&veronaGraph, "Prince Escalus");

    // Creating connections based on relationships
    addConnection(&veronaGraph, "Romeo", "Juliet");
    addConnection(&veronaGraph, "Romeo", "Mercutio");
    addConnection(&veronaGraph, "Benvolio", "Romeo");
    addConnection(&veronaGraph, "Juliet", "Nurse");
    addConnection(&veronaGraph, "Juliet", "Tybalt");
    addConnection(&veronaGraph, "Mercutio", "Tybalt");
    addConnection(&veronaGraph, "Paris", "Juliet");
    addConnection(&veronaGraph, "Lord Capulet", "Juliet");
    addConnection(&veronaGraph, "Lady Capulet", "Juliet");
    addConnection(&veronaGraph, "Prince Escalus", "Tybalt");

    // Printing the graph
    printGraph(&veronaGraph);

    // Freeing the graph (no real dynamic memory to free in this simple example)
    freeGraph(&veronaGraph);

    return 0;
}