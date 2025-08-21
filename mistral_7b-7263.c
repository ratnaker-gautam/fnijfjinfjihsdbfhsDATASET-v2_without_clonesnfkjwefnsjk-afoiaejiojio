//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 100
#define MAX_EDGES (MAX_VERTICES * (MAX_VERTICES - 1) / 2)

typedef struct {
    int vertices[MAX_VERTICES];
    int size;
} AdjMatrix;

AdjMatrix createGraph(int numVertices, int numEdges);
void addEdge(AdjMatrix *graph, int source, int destination);
int getDegree(AdjMatrix graph, int vertex);
int getAverageDegree(AdjMatrix graph);
int getMaxDegree(AdjMatrix graph);

int main() {
    srand(time(NULL));
    AdjMatrix graph = createGraph(5, 10);

    printf("Adjacency Matrix:\n");
    printAdjMatrix(graph);

    printf("\nVertex Degrees:\n");
    for (int i = 0; i < graph.size; ++i) {
        printf("Vertex %d: %d\n", i, getDegree(graph, i));
    }

    printf("\nAverage Degree: %d\n", getAverageDegree(graph));
    printf("Maximum Degree: %d\n", getMaxDegree(graph));

    return 0;
}

AdjMatrix createGraph(int numVertices, int numEdges) {
    AdjMatrix graph = {.size = numVertices};

    for (int i = 0; i < numVertices; ++i) {
        graph.vertices[i] = -1;
    }

    for (int i = 0; i < numEdges; ++i) {
        int source = rand() % numVertices;
        int destination;

        do {
            destination = rand() % numVertices;
        } while (destination == source || graph.vertices[destination] >= 0);

        addEdge(&graph, source, destination);
    }

    return graph;
}

void addEdge(AdjMatrix *graph, int source, int destination) {
    graph->vertices[source]++;
    graph->vertices[destination]++;
}

int getDegree(AdjMatrix graph, int vertex) {
    return graph.vertices[vertex];
}

int getAverageDegree(AdjMatrix graph) {
    int sum = 0;

    for (int i = 0; i < graph.size; ++i) {
        sum += graph.vertices[i];
    }

    return sum / graph.size;
}

int getMaxDegree(AdjMatrix graph) {
    int max = graph.vertices[0];

    for (int i = 1; i < graph.size; ++i) {
        if (graph.vertices[i] > max) {
            max = graph.vertices[i];
        }
    }

    return max;
}

void printAdjMatrix(AdjMatrix graph) {
    for (int i = 0; i < graph.size; ++i) {
        for (int j = 0; j < graph.size; ++j) {
            if (i == j) {
                printf("%2d ", graph.vertices[i]);
            } else {
                printf("%2d ", graph.vertices[i] > 0 ? graph.vertices[i] : ' ');
            }
        }
        printf("\n");
    }
}