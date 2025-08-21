//LLAMA2-13B DATASET v1.0 Category: Linked list operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a node in the linked list
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new node with given data
struct Node* newNode(int data) {
    struct Node* node = malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Function to insert a node at the beginning of the list
void insertAtBeginning(struct Node** head_ref, int data) {
    struct Node* new_node = newNode(data);
    new_node->next = *head_ref;
    *head_ref = new_node;
}

// Function to delete the first node of the list
struct Node* deleteFirst(struct Node** head_ref) {
    struct Node* node = *head_ref;
    *head_ref = node->next;
    free(node);
    return node;
}

// Function to find and delete all nodes containing a given value
void deleteNodesWithValue(struct Node** head_ref, int value) {
    struct Node* current = *head_ref;
    while (current != NULL) {
        if (current->data == value) {
            struct Node* next = current->next;
            free(current);
            current = next;
        } else {
            current = current->next;
        }
    }
}

int main() {
    struct Node* head = NULL;

    // Insert some nodes
    insertAtBeginning(&head, 1);
    insertAtBeginning(&head, 2);
    insertAtBeginning(&head, 3);
    insertAtBeginning(&head, 4);

    // Delete the first node
    struct Node* first = deleteFirst(&head);
    printf("First node deleted: %d\n", first->data);

    // Delete all nodes containing value 2
    deleteNodesWithValue(&head, 2);
    printf("Nodes containing 2 deleted:\n");
    printList(head);

    return 0;
}

// Utility function to print the linked list
void printList(struct Node* head) {
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}