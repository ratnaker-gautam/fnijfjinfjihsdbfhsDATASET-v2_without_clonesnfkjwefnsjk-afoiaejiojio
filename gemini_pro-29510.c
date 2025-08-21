//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct node {
    int data;
    struct node *next;
} node;

typedef struct linked_list {
    node *head;
    node *tail;
    int size;
} linked_list;

linked_list *create_linked_list() {
    linked_list *list = (linked_list *)malloc(sizeof(linked_list));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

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

void insert_at_index(linked_list *list, int index, int data) {
    if (index == 0) {
        insert_at_beginning(list, data);
    } else if (index == list->size) {
        insert_at_end(list, data);
    } else {
        node *new_node = (node *)malloc(sizeof(node));
        new_node->data = data;
        node *current_node = list->head;
        for (int i = 0; i < index - 1; i++) {
            current_node = current_node->next;
        }
        new_node->next = current_node->next;
        current_node->next = new_node;
        list->size++;
    }
}

int get_element_at_index(linked_list *list, int index) {
    if (index < 0 || index >= list->size) {
        return -1;
    } else {
        node *current_node = list->head;
        for (int i = 0; i < index; i++) {
            current_node = current_node->next;
        }
        return current_node->data;
    }
}

void delete_element_at_index(linked_list *list, int index) {
    if (index == 0) {
        node *temp = list->head;
        list->head = list->head->next;
        free(temp);
        if (list->head == NULL) {
            list->tail = NULL;
        }
    } else if (index == list->size - 1) {
        node *current_node = list->head;
        while (current_node->next != list->tail) {
            current_node = current_node->next;
        }
        free(list->tail);
        list->tail = current_node;
        current_node->next = NULL;
    } else {
        node *current_node = list->head;
        for (int i = 0; i < index - 1; i++) {
            current_node = current_node->next;
        }
        node *temp = current_node->next;
        current_node->next = current_node->next->next;
        free(temp);
    }
    list->size--;
}

void print_linked_list(linked_list *list) {
    node *current_node = list->head;
    while (current_node != NULL) {
        printf("%d ", current_node->data);
        current_node = current_node->next;
    }
    printf("\n");
}

int main() {
    linked_list *list = create_linked_list();
    insert_at_beginning(list, 1);
    insert_at_end(list, 2);
    insert_at_index(list, 1, 3);
    print_linked_list(list);
    printf("Element at index 1: %d\n", get_element_at_index(list, 1));
    delete_element_at_index(list, 1);
    print_linked_list(list);
    return 0;
}