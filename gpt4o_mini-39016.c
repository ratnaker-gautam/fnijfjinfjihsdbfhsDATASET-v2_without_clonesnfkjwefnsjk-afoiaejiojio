//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int index;
} Location;

typedef struct {
    int adjacent[MAX_LOCATIONS][MAX_LOCATIONS];
    int numLocations;
    Location locations[MAX_LOCATIONS];
} Graph;

void initGraph(Graph* graph) {
    graph->numLocations = 0;
    for (int i = 0; i < MAX_LOCATIONS; i++) {
        for (int j = 0; j < MAX_LOCATIONS; j++) {
            graph->adjacent[i][j] = INT_MAX; // Assume no edge between nodes
        }
    }
}

void addLocation(Graph* graph, const char* name) {
    if (graph->numLocations < MAX_LOCATIONS) {
        strncpy(graph->locations[graph->numLocations].name, name, MAX_NAME_LENGTH);
        graph->locations[graph->numLocations].index = graph->numLocations;
        graph->numLocations++;
        printf("Location '%s' added.\n", name);
    } else {
        printf("Maximum locations reached!\n");
    }
}

void addEdge(Graph* graph, const char* from, const char* to, int distance) {
    int fromIndex = -1, toIndex = -1;

    for (int i = 0; i < graph->numLocations; i++) {
        if (strcmp(graph->locations[i].name, from) == 0) {
            fromIndex = i;
        }
        if (strcmp(graph->locations[i].name, to) == 0) {
            toIndex = i;
        }
    }

    if (fromIndex != -1 && toIndex != -1) {
        graph->adjacent[fromIndex][toIndex] = distance;
        graph->adjacent[toIndex][fromIndex] = distance; // For undirected graph
        printf("Edge added between '%s' and '%s' with distance %d.\n", from, to, distance);
    } else {
        printf("One or both locations not found!\n");
    }
}

void displayGraph(Graph* graph) {
    printf("\nTransportation Network:\n");
    for (int i = 0; i < graph->numLocations; i++) {
        printf("Location: %s\n", graph->locations[i].name);
        for (int j = 0; j < graph->numLocations; j++) {
            if (graph->adjacent[i][j] != INT_MAX) {
                printf("   -> %s : %d\n", graph->locations[j].name, graph->adjacent[i][j]);
            }
        }
    }
}

void dijkstra(Graph* graph, const char* startLocation) {
    int distances[MAX_LOCATIONS];
    int visited[MAX_LOCATIONS];
    int startIndex = -1;

    for (int i = 0; i < graph->numLocations; i++) {
        distances[i] = INT_MAX;
        visited[i] = 0;
        if (strcmp(graph->locations[i].name, startLocation) == 0) {
            startIndex = i;
        }
    }

    if (startIndex == -1) {
        printf("Starting location not found.\n");
        return;
    }
    
    distances[startIndex] = 0;

    for (int count = 0; count < graph->numLocations - 1; count++) {
        int minDistance = INT_MAX;
        int minIndex;

        for (int v = 0; v < graph->numLocations; v++) {
            if (!visited[v] && distances[v] <= minDistance) {
                minDistance = distances[v];
                minIndex = v;
            }
        }

        visited[minIndex] = 1;

        for (int v = 0; v < graph->numLocations; v++) {
            if (!visited[v] && graph->adjacent[minIndex][v] != INT_MAX &&
                distances[minIndex] != INT_MAX &&
                distances[minIndex] + graph->adjacent[minIndex][v] < distances[v]) {
                distances[v] = distances[minIndex] + graph->adjacent[minIndex][v];
            }
        }
    }

    // Output the final distances
    printf("Shortest distances from '%s':\n", startLocation);
    for (int i = 0; i < graph->numLocations; i++) {
        if (distances[i] != INT_MAX) {
            printf("   To '%s' : %d\n", graph->locations[i].name, distances[i]);
        } else {
            printf("   To '%s' : No path\n", graph->locations[i].name);
        }
    }
}

int main() {
    Graph cityGraph;
    initGraph(&cityGraph);

    addLocation(&cityGraph, "Park");
    addLocation(&cityGraph, "Library");
    addLocation(&cityGraph, "Cafe");
    addLocation(&cityGraph, "School");
    addLocation(&cityGraph, "Mall");

    addEdge(&cityGraph, "Park", "Library", 5);
    addEdge(&cityGraph, "Park", "Cafe", 3);
    addEdge(&cityGraph, "Library", "School", 2);
    addEdge(&cityGraph, "Cafe", "Mall", 4);
    addEdge(&cityGraph, "Library", "Mall", 7);

    displayGraph(&cityGraph);

    dijkstra(&cityGraph, "Park");

    return 0;
}