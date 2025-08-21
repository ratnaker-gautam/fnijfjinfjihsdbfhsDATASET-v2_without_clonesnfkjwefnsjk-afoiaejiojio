//Falcon2-11B DATASET v1.0 Category: Graph representation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 10
#define INF 100000

typedef struct {
    int vertex;
    int distance;
    bool visited;
} Vertex;

int graph[MAX_VERTICES][MAX_VERTICES];
Vertex vertices[MAX_VERTICES];
int numVertices, numEdges;

void initializeGraph() {
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            graph[i][j] = INF;
        }
    }
}

void addEdge(int source, int destination) {
    graph[source][destination] = 1;
    graph[destination][source] = 1;
}

void bfs(int startVertex) {
    int numVisited = 0;
    int queue[MAX_VERTICES];
    int front = 0;

    for (int i = 0; i < MAX_VERTICES; i++) {
        vertices[i].vertex = i;
        vertices[i].distance = INF;
        vertices[i].visited = false;
    }

    vertices[startVertex].distance = 0;
    vertices[startVertex].visited = true;

    for (int i = 0; i < numVertices; i++) {
        if (vertices[i].visited == false) {
            continue;
        }

        for (int j = 0; j < numVertices; j++) {
            if (graph[i][j] == 1 && vertices[j].visited == false) {
                vertices[j].distance = vertices[i].distance + 1;
                vertices[j].visited = true;

                queue[front] = j;
                front = (front + 1) % MAX_VERTICES;
            }
        }
    }

    printf("Breadth-first search: ");
    for (int i = 0; i < numVertices; i++) {
        printf("%d ", vertices[i].vertex);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    numVertices = rand() % MAX_VERTICES + 1;
    numEdges = rand() % MAX_VERTICES * 2 + 1;

    printf("Number of vertices: %d\n", numVertices);
    printf("Number of edges: %d\n", numEdges);

    initializeGraph();

    for (int i = 0; i < numEdges; i++) {
        int source = rand() % numVertices;
        int destination = rand() % numVertices;

        addEdge(source, destination);
    }

    int startVertex = rand() % numVertices;
    bfs(startVertex);

    return 0;
}