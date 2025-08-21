//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// A custom data structure to represent a node in a linked list
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// A custom data structure to represent a linked list
typedef struct LinkedList {
    Node *head;
    Node *tail;
} LinkedList;

// Create a new linked list
LinkedList *create_linked_list() {
    LinkedList *list = malloc(sizeof(LinkedList));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    return list;
}

// Insert a new node at the head of the linked list
void insert_at_head(LinkedList *list, int data) {
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        return;
    }
    new_node->data = data;
    new_node->next = list->head;
    list->head = new_node;
    if (list->tail == NULL) {
        list->tail = new_node;
    }
}

// Insert a new node at the tail of the linked list
void insert_at_tail(LinkedList *list, int data) {
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        return;
    }
    new_node->data = data;
    new_node->next = NULL;
    if (list->tail == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
}

// Delete a node from the linked list by its data
void delete_node(LinkedList *list, int data) {
    Node *current = list->head;
    Node *previous = NULL;
    while (current != NULL) {
        if (current->data == data) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            if (current == list->tail) {
                list->tail = previous;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

// Print the linked list
void print_linked_list(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

// Free the linked list
void free_linked_list(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int main() {
    // Create a new linked list
    LinkedList *list = create_linked_list();

    // Insert some data into the linked list
    insert_at_head(list, 1);
    insert_at_head(list, 2);
    insert_at_head(list, 3);
    insert_at_tail(list, 4);
    insert_at_tail(list, 5);
    insert_at_tail(list, 6);

    // Print the linked list
    print_linked_list(list);

    // Delete a node from the linked list
    delete_node(list, 3);

    // Print the linked list again
    print_linked_list(list);

    // Free the linked list
    free_linked_list(list);

    return 0;
}