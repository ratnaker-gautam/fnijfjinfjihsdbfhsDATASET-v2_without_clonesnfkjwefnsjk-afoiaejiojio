//Falcon-180B DATASET v1.0 Category: Memory management ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// structure for a node
struct Node {
    int data;
    struct Node* next;
};

// function to create a new node with given data
struct Node* newNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// function to add a node at the beginning of the list
void push(struct Node** head_ref, int new_data) {
    struct Node* new_node = newNode(new_data);
    new_node->next = *head_ref;
    *head_ref = new_node;
}

// function to add a node at the end of the list
void append(struct Node** head_ref, int new_data) {
    struct Node* new_node = newNode(new_data);
    struct Node* last = *head_ref;
    if (*head_ref == NULL) {
        new_node->next = NULL;
        *head_ref = new_node;
        return;
    }
    while (last->next!= NULL)
        last = last->next;
    last->next = new_node;
    return;
}

// function to add a node after a given position in the list
void insertAfter(struct Node* prev_node, int new_data) {
    if (prev_node == NULL) {
        printf("The given previous node cannot be NULL");
        return;
    }
    struct Node* new_node = newNode(new_data);
    new_node->next = prev_node->next;
    prev_node->next = new_node;
}

// function to delete a node from the list
void deleteNode(struct Node **head_ref, struct Node *del) {
    struct Node* temp = *head_ref;
    if (temp == del)
        return (*head_ref) = temp->next;
    while (temp!= NULL && temp!= del) {
        temp = temp->next;
    }
    if (temp == NULL)
        return;
    temp->next = temp->next->next;
}

// function to print the list
void printList(struct Node* node) {
    while (node!= NULL) {
        printf(" %d ", node->data);
        node = node->next;
    }
}

// main function
int main() {
    struct Node* head = NULL;

    // create a linked list 1->2->3->4->5
    push(&head, 1);
    push(&head, 2);
    push(&head, 3);
    push(&head, 4);
    push(&head, 5);

    // print the list
    printf("Created Linked List: ");
    printList(head);

    // add a node at the beginning of the list
    push(&head, 0);

    // print the list after adding a node at the beginning
    printf("\nList after adding a node at the beginning: ");
    printList(head);

    // add a node at the end of the list
    append(&head, 6);

    // print the list after adding a node at the end
    printf("\nList after adding a node at the end: ");
    printList(head);

    // insert a node after a given position in the list
    insertAfter(head->next, 7);

    // print the list after inserting a node
    printf("\nList after inserting a node: ");
    printList(head);

    // delete a node from the list
    deleteNode(&head, head->next->next);

    // print the list after deleting a node
    printf("\nList after deleting a node: ");
    printList(head);

    return 0;
}