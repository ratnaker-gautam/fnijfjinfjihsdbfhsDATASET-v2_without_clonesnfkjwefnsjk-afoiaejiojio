//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_LENGTH 1024

typedef struct node {
    int data;
    struct node* next;
} Node;

Node* create_node(int data) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

void print_list(Node* head) {
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    // Create a list of nodes with random data
    Node* head = NULL;
    for (int i = 0; i < MAX_NODES; i++) {
        head = create_node(rand() % 100);
        head->next = create_node(rand() % 100);
    }

    // Define a "smart" function to insert nodes into the list
    // This function will check if the node being inserted is already in the list,
    // and if so, it will not insert it, but instead return the node that
    // was already in the list with the same data.
    Node* insert_node(Node* head, int data) {
        Node* current = head;
        Node* previous = NULL;
        while (current != NULL) {
            if (current->data == data) {
                // Node already in the list, return the existing node
                return current;
            }
            previous = current;
            current = current->next;
        }
        // Node not found, insert new node
        Node* new_node = create_node(data);
        if (head == NULL) {
            head = new_node;
        } else {
            previous->next = new_node;
        }
        new_node->next = NULL;
        return new_node;
    }

    // Test the "smart" insertion function
    Node* node1 = insert_node(head, 50);
    Node* node2 = insert_node(head, 25);
    Node* node3 = insert_node(head, 75);

    // Print the list
    print_list(head);

    return 0;
}