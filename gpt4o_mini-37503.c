//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    int node_id;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} Network;

void init_network(Network* network) {
    network->head = NULL;
    network->count = 0;
}

Node* create_node(const char* name, int id) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node != NULL) {
        strncpy(new_node->name, name, MAX_NAME_LENGTH);
        new_node->node_id = id;
        new_node->next = NULL;
    }
    return new_node;
}

void add_node(Network* network, const char* name, int id) {
    Node* new_node = create_node(name, id);
    if (new_node == NULL) {
        printf("Failed to allocate memory for new node.\n");
        return;
    }
    
    new_node->next = network->head;
    network->head = new_node;
    network->count++;
    printf("Node added: %s (ID: %d)\n", name, id);
}

void display_network(const Network* network) {
    Node* current = network->head;
    printf("Network Topology:\n");
    while (current != NULL) {
        printf("Node ID: %d, Name: %s\n", current->node_id, current->name);
        current = current->next;
    }
}

void free_network(Network* network) {
    Node* current = network->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    network->head = NULL;
    network->count = 0;
}

void remove_node(Network* network, int id) {
    Node* current = network->head;
    Node* previous = NULL;
    
    while (current != NULL && current->node_id != id) {
        previous = current;
        current = current->next;
    }
    
    if (current == NULL) {
        printf("Node with ID %d not found.\n", id);
        return;
    }
    
    if (previous == NULL) {
        network->head = current->next; // Node to be removed is the head
    } else {
        previous->next = current->next; // Bypass the node to remove it
    }
    
    free(current);
    network->count--;
    printf("Node removed: ID %d\n", id);
}

int main() {
    Network network;
    init_network(&network);
    
    add_node(&network, "Router1", 1);
    add_node(&network, "Switch1", 2);
    add_node(&network, "Firewall1", 3);
    display_network(&network);
    
    remove_node(&network, 2);
    display_network(&network);
    
    free_network(&network);
    
    return 0;
}