//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a node in a doubly linked list
struct node {
    int data;
    struct node *prev;
    struct node *next;
};

// Define a doubly linked list
struct list {
    struct node *head;
    struct node *tail;
    int size;
};

// Create a new node
struct node *create_node(int data) {
    struct node *new_node = malloc(sizeof(struct node));
    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = NULL;
    return new_node;
}

// Create a new doubly linked list
struct list *create_list() {
    struct list *new_list = malloc(sizeof(struct list));
    new_list->head = NULL;
    new_list->tail = NULL;
    new_list->size = 0;
    return new_list;
}

// Insert a node at the beginning of a doubly linked list
void insert_at_beginning(struct list *list, int data) {
    struct node *new_node = create_node(data);
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        new_node->next = list->head;
        list->head->prev = new_node;
        list->head = new_node;
    }
    list->size++;
}

// Insert a node at the end of a doubly linked list
void insert_at_end(struct list *list, int data) {
    struct node *new_node = create_node(data);
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        new_node->prev = list->tail;
        list->tail = new_node;
    }
    list->size++;
}

// Insert a node at a specific index in a doubly linked list
void insert_at_index(struct list *list, int index, int data) {
    if (index == 0) {
        insert_at_beginning(list, data);
    } else if (index == list->size) {
        insert_at_end(list, data);
    } else {
        struct node *new_node = create_node(data);
        struct node *current_node = list->head;
        for (int i = 0; i < index; i++) {
            current_node = current_node->next;
        }
        new_node->next = current_node->next;
        current_node->next->prev = new_node;
        current_node->next = new_node;
        new_node->prev = current_node;
        list->size++;
    }
}

// Delete a node from the beginning of a doubly linked list
void delete_from_beginning(struct list *list) {
    if (list->head == NULL) {
        return;
    }
    struct node *temp = list->head;
    list->head = list->head->next;
    if (list->head != NULL) {
        list->head->prev = NULL;
    }
    free(temp);
    list->size--;
}

// Delete a node from the end of a doubly linked list
void delete_from_end(struct list *list) {
    if (list->head == NULL) {
        return;
    }
    struct node *temp = list->tail;
    list->tail = list->tail->prev;
    if (list->tail != NULL) {
        list->tail->next = NULL;
    }
    free(temp);
    list->size--;
}

// Delete a node from a specific index in a doubly linked list
void delete_from_index(struct list *list, int index) {
    if (index == 0) {
        delete_from_beginning(list);
    } else if (index == list->size - 1) {
        delete_from_end(list);
    } else {
        struct node *current_node = list->head;
        for (int i = 0; i < index; i++) {
            current_node = current_node->next;
        }
        current_node->prev->next = current_node->next;
        current_node->next->prev = current_node->prev;
        free(current_node);
        list->size--;
    }
}

// Print a doubly linked list
void print_list(struct list *list) {
    struct node *current_node = list->head;
    while (current_node != NULL) {
        printf("%d ", current_node->data);
        current_node = current_node->next;
    }
    printf("\n");
}

// Main function
int main() {
    struct list *list = create_list();

    // Insert some nodes into the list
    insert_at_beginning(list, 1);
    insert_at_end(list, 2);
    insert_at_index(list, 1, 3);

    // Print the list
    print_list(list);

    // Delete a node from the beginning of the list
    delete_from_beginning(list);

    // Print the list
    print_list(list);

    // Delete a node from the end of the list
    delete_from_end(list);

    // Print the list
    print_list(list);

    // Delete a node from a specific index in the list
    delete_from_index(list, 1);

    // Print the list
    print_list(list);

    return 0;
}