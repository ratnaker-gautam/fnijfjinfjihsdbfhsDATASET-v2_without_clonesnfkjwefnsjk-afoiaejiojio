//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 255

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* next;
} Node;

struct Index {
    char index_key[MAX_NAME_LENGTH];
    Node* head;
};

int main() {
    struct Index* index = malloc(sizeof(struct Index));
    index->head = NULL;

    // Insert nodes into the index
    insert_node(index, "John Doe");
    insert_node(index, "Jane Doe");
    insert_node(index, "Peter Pan");

    // Search for a node
    search_node(index, "Jane Doe");

    // Free the index
    free(index);

    return 0;
}

void insert_node(struct Index* index, char* name) {
    // Allocate a new node
    Node* new_node = malloc(sizeof(Node));
    strcpy(new_node->name, name);

    // If the head is NULL, make it the first node
    if (index->head == NULL) {
        index->head = new_node;
    } else {
        // Traverse the linked list until the end
        Node* current_node = index->head;
        while (current_node->next) {
            current_node = current_node->next;
        }

        // Insert the new node at the end
        current_node->next = new_node;
    }
}

void search_node(struct Index* index, char* name) {
    // Traverse the linked list
    Node* current_node = index->head;
    while (current_node) {
        // Check if the node name matches the search name
        if (strcmp(current_node->name, name) == 0) {
            // Node found
            printf("Node found: %s\n", current_node->name);
            return;
        }

        // Move to the next node
        current_node = current_node->next;
    }

    // Node not found
    printf("Node not found: %s\n", name);
}