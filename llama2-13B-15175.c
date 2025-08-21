//LLAMA2-13B DATASET v1.0 Category: Graph representation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node struct for representing graph nodes
struct Node {
    int data;
    struct Node *next;
    struct Node *prev;
};

// Graph struct for representing the graph
struct Graph {
    struct Node *head;
    struct Node *tail;
};

// Function for adding a node to the graph
void addNode(struct Graph *g, int data) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = g->head;
    newNode->prev = NULL;
    if (g->head == NULL) {
        g->head = newNode;
        g->tail = newNode;
    } else {
        g->head->prev = newNode;
        newNode->next = g->head;
        g->head = newNode;
    }
}

// Function for removing a node from the graph
void removeNode(struct Graph *g, int data) {
    struct Node *node = g->head;
    struct Node *prev = NULL;
    while (node != NULL && node->data != data) {
        prev = node;
        node = node->next;
    }
    if (node != NULL) {
        if (prev == NULL) {
            g->head = node->next;
        } else {
            prev->next = node->next;
        }
        node->next->prev = prev;
        free(node);
    }
}

// Function for traversing the graph in a depth-first manner
void dfs(struct Graph *g) {
    struct Node *node = g->head;
    while (node != NULL) {
        printf("%d ", node->data);
        node = node->next;
    }
    printf("\n");
}

// Function for traversing the graph in a breadth-first manner
void bfs(struct Graph *g) {
    struct Node *node = g->head;
    struct Node *queue[10];
    int i = 0;
    while (node != NULL) {
        queue[i++] = node;
        node = node->next;
    }
    while (i > 0) {
        node = queue[i - 1];
        printf("%d ", node->data);
        i--;
        node = node->next;
    }
    printf("\n");
}

int main() {
    struct Graph *g = (struct Graph *)malloc(sizeof(struct Graph));
    addNode(g, 1);
    addNode(g, 2);
    addNode(g, 3);
    addNode(g, 4);
    addNode(g, 5);
    removeNode(g, 3);
    dfs(g);
    bfs(g);
    return 0;
}