//Falcon2-11B DATASET v1.0 Category: Linked list operations ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

// Node structure
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Function to insert a new node at the specified position
Node* insert_node(Node* head, int new_data, int position) {
    if (head == NULL) {
        return NULL;
    }
    
    if (position == 0) {
        Node* new_node = (Node*)malloc(sizeof(Node));
        new_node->data = new_data;
        new_node->next = head;
        return new_node;
    }
    
    Node* current = head;
    int i = 0;
    while (current->next!= NULL && i < position - 1) {
        current = current->next;
        i++;
    }
    
    if (i < position - 1) {
        Node* new_node = (Node*)malloc(sizeof(Node));
        new_node->data = new_data;
        new_node->next = current->next;
        current->next = new_node;
        return head;
    }
    
    return head;
}

// Function to print the linked list
void print_list(Node* head) {
    while (head!= NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

// Function to delete a node at the specified position
Node* delete_node(Node* head, int position) {
    if (head == NULL) {
        return NULL;
    }
    
    if (position == 0) {
        Node* temp = head->next;
        free(head);
        return temp;
    }
    
    Node* current = head;
    int i = 0;
    while (current->next!= NULL && i < position - 1) {
        current = current->next;
        i++;
    }
    
    if (i < position - 1) {
        Node* temp = current->next;
        current->next = current->next->next;
        free(temp);
        return head;
    }
    
    return head;
}

int main() {
    Node* head = NULL;
    head = insert_node(head, 5, 0);
    head = insert_node(head, 2, 1);
    head = insert_node(head, 3, 2);
    head = insert_node(head, 7, 3);
    print_list(head);
    printf("Deleted node at position 2\n");
    head = delete_node(head, 2);
    print_list(head);
    return 0;
}