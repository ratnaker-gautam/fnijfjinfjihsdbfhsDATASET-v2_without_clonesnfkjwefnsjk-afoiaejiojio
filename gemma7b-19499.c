//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of nodes in the index
#define MAX_NODES 100

// Define the structure of a node in the index
typedef struct Node {
    int key;
    struct Node* next;
} Node;

// Create a linked list to store the index
Node* index = NULL;

// Insert a key into the index
void insertKey(int key) {
    // Allocate a new node
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;
    newNode->next = NULL;

    // If the index is empty, make it the first node
    if (index == NULL) {
        index = newNode;
    } else {
        // Traverse the index until the last node is reached
        Node* current = index;
        while (current->next != NULL) {
            current = current->next;
        }

        // Insert the new node at the end
        current->next = newNode;
    }
}

// Search for a key in the index
int searchKey(int key) {
    // Traverse the index
    Node* current = index;
    while (current) {
        // If the key is found, return its position
        if (current->key == key) {
            return current->key;
        }

        // Move to the next node
        current = current->next;
    }

    // Key not found
    return -1;
}

int main() {
    // Insert keys into the index
    insertKey(10);
    insertKey(20);
    insertKey(30);
    insertKey(40);
    insertKey(50);

    // Search for keys in the index
    int result = searchKey(20);
    if (result != -1) {
        printf("Key found: %d\n", result);
    } else {
        printf("Key not found.\n");
    }

    return 0;
}