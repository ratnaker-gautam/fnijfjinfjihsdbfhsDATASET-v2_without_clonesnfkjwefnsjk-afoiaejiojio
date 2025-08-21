//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the node structure
typedef struct node {
    int data;
    struct node *next;
} node;

// Define the linked list structure
typedef struct linked_list {
    node *head;
    node *tail;
    int size;
} linked_list;

// Create a new linked list
linked_list *create_linked_list() {
    linked_list *list = (linked_list *)malloc(sizeof(linked_list));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

// Insert a new node at the beginning of the linked list
void insert_at_beginning(linked_list *list, int data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->next = list->head;
    list->head = new_node;
    if (list->tail == NULL) {
        list->tail = new_node;
    }
    list->size++;
}

// Insert a new node at the end of the linked list
void insert_at_end(linked_list *list, int data) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->next = NULL;
    if (list->tail == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
}

// Insert a new node at a specific position in the linked list
void insert_at_position(linked_list *list, int data, int position) {
    if (position < 0 || position > list->size) {
        printf("Invalid position!\n");
        return;
    }

    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;

    if (position == 0) {
        insert_at_beginning(list, data);
    } else if (position == list->size) {
        insert_at_end(list, data);
    } else {
        node *current_node = list->head;
        for (int i = 0; i < position - 1; i++) {
            current_node = current_node->next;
        }
        new_node->next = current_node->next;
        current_node->next = new_node;
        list->size++;
    }
}

// Delete the first node from the linked list
void delete_first_node(linked_list *list) {
    if (list->head == NULL) {
        printf("Linked list is empty!\n");
        return;
    }

    node *temp = list->head;
    list->head = list->head->next;
    if (list->head == NULL) {
        list->tail = NULL;
    }
    free(temp);
    list->size--;
}

// Delete the last node from the linked list
void delete_last_node(linked_list *list) {
    if (list->head == NULL) {
        printf("Linked list is empty!\n");
        return;
    }

    node *current_node = list->head;
    node *previous_node = NULL;
    while (current_node->next != NULL) {
        previous_node = current_node;
        current_node = current_node->next;
    }

    if (previous_node == NULL) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        previous_node->next = NULL;
        list->tail = previous_node;
    }
    free(current_node);
    list->size--;
}

// Delete a node from a specific position in the linked list
void delete_node_at_position(linked_list *list, int position) {
    if (position < 0 || position >= list->size) {
        printf("Invalid position!\n");
        return;
    }

    node *current_node = list->head;
    node *previous_node = NULL;

    for (int i = 0; i < position; i++) {
        previous_node = current_node;
        current_node = current_node->next;
    }

    if (previous_node == NULL) {
        list->head = current_node->next;
    } else {
        previous_node->next = current_node->next;
    }

    if (current_node == list->tail) {
        list->tail = previous_node;
    }

    free(current_node);
    list->size--;
}

// Print the linked list
void print_linked_list(linked_list *list) {
    node *current_node = list->head;
    while (current_node != NULL) {
        printf("%d ", current_node->data);
        current_node = current_node->next;
    }
    printf("\n");
}

// Get the size of the linked list
int get_size(linked_list *list) {
    return list->size;
}

// Reverse the linked list
void reverse_linked_list(linked_list *list) {
    node *current_node = list->head;
    node *previous_node = NULL;
    node *next_node = NULL;

    while (current_node != NULL) {
        next_node = current_node->next;
        current_node->next = previous_node;
        previous_node = current_node;
        current_node = next_node;
    }

    list->head = previous_node;
}

int main() {
    // Create a linked list
    linked_list *list = create_linked_list();

    // Insert some data into the linked list
    insert_at_beginning(list, 10);
    insert_at_end(list, 20);
    insert_at_position(list, 30, 1);
    insert_at_position(list, 40, 3);

    // Print the linked list
    print_linked_list(list);

    // Get the size of the linked list
    printf("Size of the linked list: %d\n", get_size(list));

    // Reverse the linked list
    reverse_linked_list(list);

    // Print the reversed linked list
    print_linked_list(list);

    // Delete the first node from the linked list
    delete_first_node(list);

    // Print the linked list
    print_linked_list(list);

    // Delete the last node from the linked list
    delete_last_node(list);

    // Print the linked list
    print_linked_list(list);

    // Delete a node from a specific position in the linked list
    delete_node_at_position(list, 1);

    // Print the linked list
    print_linked_list(list);

    // Free the linked list
    while (list->head != NULL) {
        delete_first_node(list);
    }
    free(list);

    return 0;
}