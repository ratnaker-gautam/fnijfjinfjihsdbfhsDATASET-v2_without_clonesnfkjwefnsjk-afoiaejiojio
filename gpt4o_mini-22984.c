//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 50
#define MAX_NAME_LEN 20

typedef struct Node {
    int id;
    char name[MAX_NAME_LEN];
    struct Node* connections[MAX_NODES];
    int connection_count;
} Node;

Node* create_node(int id, const char* name);
void connect_nodes(Node* a, Node* b);
void display_network(Node* nodes[], int node_count);
void free_network(Node* nodes[], int node_count);

int main() {
    Node* nodes[MAX_NODES];
    int node_count = 0;
    
    char command[100];
    
    while (1) {
        printf("Enter command (add/show/connect/exit): ");
        fgets(command, sizeof(command), stdin);
        
        // Remove the trailing newline character
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "add") == 0) {
            if (node_count >= MAX_NODES) {
                printf("Max nodes reached!\n");
                continue;
            }
            int id;
            char name[MAX_NAME_LEN];
            printf("Enter node ID (integer): ");
            scanf("%d", &id);
            printf("Enter node name (up to %d characters): ", MAX_NAME_LEN - 1);
            scanf("%s", name);
            getchar(); // to consume leftover newline

            nodes[node_count++] = create_node(id, name);
            printf("Node '%s' with ID %d added.\n", name, id);
        } 
        else if (strcmp(command, "show") == 0) {
            display_network(nodes, node_count);
        } 
        else if (strcmp(command, "connect") == 0) {
            int id1, id2;
            printf("Enter ID of first node: ");
            scanf("%d", &id1);
            printf("Enter ID of second node: ");
            scanf("%d", &id2);
            getchar(); // to consume leftover newline

            Node* node1 = NULL;
            Node* node2 = NULL;
            
            for (int i = 0; i < node_count; i++) {
                if (nodes[i]->id == id1) {
                    node1 = nodes[i];
                }
                if (nodes[i]->id == id2) {
                    node2 = nodes[i];
                }
            }
            if (node1 && node2) {
                connect_nodes(node1, node2);
                printf("Connected node '%s' to '%s'.\n", node1->name, node2->name);
            } else {
                printf("One or both nodes not found!\n");
            }
        } 
        else if (strcmp(command, "exit") == 0) {
            free_network(nodes, node_count);
            printf("Exiting program.\n");
            break;
        } 
        else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}

Node* create_node(int id, const char* name) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->id = id;
    strcpy(new_node->name, name);
    new_node->connection_count = 0;
    return new_node;
}

void connect_nodes(Node* a, Node* b) {
    if (a->connection_count < MAX_NODES) {
        a->connections[a->connection_count++] = b;
    }
    if (b->connection_count < MAX_NODES) {
        b->connections[b->connection_count++] = a;
    }
}

void display_network(Node* nodes[], int node_count) {
    printf("\nNetwork Topology:\n");
    for (int i = 0; i < node_count; i++) {
        Node* node = nodes[i];
        printf("Node ID: %d, Name: %s, Connections: ", node->id, node->name);
        for (int j = 0; j < node->connection_count; j++) {
            if (j > 0) printf(", ");
            printf("%s", node->connections[j]->name);
        }
        printf("\n");
    }
}

void free_network(Node* nodes[], int node_count) {
    for (int i = 0; i < node_count; i++) {
        free(nodes[i]);
    }
}