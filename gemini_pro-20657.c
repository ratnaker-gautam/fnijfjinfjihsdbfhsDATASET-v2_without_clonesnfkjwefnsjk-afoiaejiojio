//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int data;
    struct node *next;
} node_t;

typedef struct {
    int size;
    node_t *head;
    node_t *tail;
} list_t;

list_t *create_list() {
    list_t *list = malloc(sizeof(list_t));
    list->size = 0;
    list->head = NULL;
    list->tail = NULL;
    return list;
}

void insert_at_head(list_t *list, int data) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = list->head;
    list->head = new_node;
    if (list->tail == NULL) {
        list->tail = new_node;
    }
    list->size++;
}

void insert_at_tail(list_t *list, int data) {
    node_t *new_node = malloc(sizeof(node_t));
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

void insert_at_index(list_t *list, int index, int data) {
    if (index == 0) {
        insert_at_head(list, data);
        return;
    }
    if (index == list->size) {
        insert_at_tail(list, data);
        return;
    }
    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    node_t *current = list->head;
    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }
    new_node->next = current->next;
    current->next = new_node;
    list->size++;
}

void delete_at_head(list_t *list) {
    if (list->head == NULL) {
        return;
    }
    node_t *current = list->head;
    list->head = current->next;
    free(current);
    list->size--;
}

void delete_at_tail(list_t *list) {
    if (list->tail == NULL) {
        return;
    }
    node_t *current = list->head;
    while (current->next != list->tail) {
        current = current->next;
    }
    free(list->tail);
    list->tail = current;
    list->size--;
}

void delete_at_index(list_t *list, int index) {
    if (index == 0) {
        delete_at_head(list);
        return;
    }
    if (index == list->size - 1) {
        delete_at_tail(list);
        return;
    }
    node_t *current = list->head;
    for (int i = 0; i < index - 1; i++) {
        current = current->next;
    }
    node_t *next = current->next->next;
    free(current->next);
    current->next = next;
    list->size--;
}

void print_list(list_t *list) {
    node_t *current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    list_t *list = create_list();
    insert_at_head(list, 1);
    insert_at_tail(list, 2);
    insert_at_index(list, 1, 3);
    print_list(list);  // 1 3 2
    delete_at_head(list);
    print_list(list);  // 3 2
    delete_at_tail(list);
    print_list(list);  // 3
    delete_at_index(list, 0);
    print_list(list);  // empty list
    return 0;
}