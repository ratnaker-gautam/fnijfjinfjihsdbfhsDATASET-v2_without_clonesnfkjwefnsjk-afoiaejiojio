//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE_NUM 10

typedef struct Node {
    int index;
    struct Node* next;
} Node;

int main() {
    Node* head = NULL;
    char** graph = NULL;

    // Create a graph
    graph = (char**)malloc(MAX_NODE_NUM * sizeof(char*));
    for (int i = 0; i < MAX_NODE_NUM; i++) {
        graph[i] = (char*)malloc(MAX_NODE_NUM * sizeof(char));
    }

    // Add nodes to the graph
    head = (Node*)malloc(sizeof(Node));
    head->index = 0;
    head->next = NULL;
    insertNode(head, graph);

    head = (Node*)malloc(sizeof(Node));
    head->index = 1;
    head->next = NULL;
    insertNode(head, graph);

    head = (Node*)malloc(sizeof(Node));
    head->index = 2;
    head->next = NULL;
    insertNode(head, graph);

    // Map the network topology
    mapNetworkTopology(graph);

    // Print the topology
    printTopology(graph);

    // Free the memory
    freeGraph(graph);

    return 0;
}

void insertNode(Node* head, char** graph) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->index = head->index + 1;
    newNode->next = NULL;

    head->next = newNode;
    graph[head->index] = graph[newNode->index] = "A";
}

void mapNetworkTopology(char** graph) {
    for (int i = 0; i < MAX_NODE_NUM; i++) {
        for (int j = 0; j < MAX_NODE_NUM; j++) {
            if (graph[i][j] == 'A') {
                printf("Node %d is connected to Node %d.\n", i, j);
            }
        }
    }
}

void printTopology(char** graph) {
    for (int i = 0; i < MAX_NODE_NUM; i++) {
        for (int j = 0; j < MAX_NODE_NUM; j++) {
            printf("%c ", graph[i][j]);
        }
        printf("\n");
    }
}

void freeGraph(char** graph) {
    for (int i = 0; i < MAX_NODE_NUM; i++) {
        free(graph[i]);
    }
    free(graph);
}