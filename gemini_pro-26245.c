//GEMINI-pro DATASET v1.0 Category: Educational ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int data;
    struct node *next;
} node_t;

typedef struct list {
    node_t *head;
    node_t *tail;
} list_t;

list_t *create_list() {
    list_t *list = (list_t *)malloc(sizeof(list_t));
    list->head = list->tail = NULL;
    return list;
}

void insert_at_head(list_t *list, int data) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = list->head;
    list->head = new_node;
    if (list->tail == NULL) {
        list->tail = new_node;
    }
}

void insert_at_tail(list_t *list, int data) {
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = NULL;
    if (list->tail == NULL) {
        list->head = list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
}

void remove_from_head(list_t *list) {
    if (list->head == NULL) {
        return;
    }
    node_t *old_head = list->head;
    list->head = list->head->next;
    if (list->head == NULL) {
        list->tail = NULL;
    }
    free(old_head);
}

void remove_from_tail(list_t *list) {
    if (list->tail == NULL) {
        return;
    }
    node_t *current = list->head;
    while (current->next != list->tail) {
        current = current->next;
    }
    node_t *old_tail = list->tail;
    list->tail = current;
    current->next = NULL;
    if (list->tail == NULL) {
        list->head = NULL;
    }
    free(old_tail);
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
    insert_at_head(list, 2);
    insert_at_head(list, 3);
    insert_at_tail(list, 4);
    insert_at_tail(list, 5);
    insert_at_tail(list, 6);
    print_list(list);
    remove_from_head(list);
    remove_from_tail(list);
    print_list(list);
    return 0;
}