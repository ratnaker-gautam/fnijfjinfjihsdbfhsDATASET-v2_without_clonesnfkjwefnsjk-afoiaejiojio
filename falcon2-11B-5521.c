//Falcon2-11B DATASET v1.0 Category: Data structures visualization ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>

// Define the structure for a node in the linked list
typedef struct node {
    int data;
    struct node* next;
} Node;

// Function to add a new node at the beginning of the linked list
void add_node(Node** head_ref, int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = *head_ref;
    *head_ref = new_node;
}

// Function to display the elements of the linked list
void display_list(Node* head) {
    Node* current = head;
    while (current!= NULL) {
        printf("Element: %d\n", current->data);
        current = current->next;
    }
}

// Function to delete a node from the linked list
void delete_node(Node** head_ref, int data) {
    Node* current = *head_ref;
    Node* prev = NULL;
    while (current!= NULL && current->data!= data) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        printf("Element not found in the list\n");
        return;
    }
    if (prev == NULL) {
        *head_ref = current->next;
    } else {
        prev->next = current->next;
    }
    free(current);
}

int main(int argc, char** argv) {
    int num_elements = 5;
    Node* head = NULL;

    // Initialize the linked list with 5 elements
    for (int i = 0; i < num_elements; i++) {
        add_node(&head, i + 1);
    }

    // Display the linked list
    printf("Initial List: ");
    display_list(head);

    // Delete an element from the linked list
    delete_node(&head, 2);

    // Display the updated linked list
    printf("\nUpdated List: ");
    display_list(head);

    return 0;
}