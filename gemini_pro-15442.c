//GEMINI-pro DATASET v1.0 Category: Educational ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct node {
    int data;
    struct node *next;
} node_t;

typedef struct list {
    node_t *head;
    node_t *tail;
    int size;
} list_t;

list_t *create_list() {
    list_t *list = malloc(sizeof(list_t));
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void free_list(list_t *list) {
    node_t *current = list->head;
    while (current != NULL) {
        node_t *next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

void insert_at_head(list_t *list, int data) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = list->head;
    if (list->head == NULL) {
        list->tail = new_node;
    }
    list->head = new_node;
    list->size++;
}

void insert_at_tail(list_t *list, int data) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = NULL;
    if (list->tail == NULL) {
        list->head = new_node;
    } else {
        list->tail->next = new_node;
    }
    list->tail = new_node;
    list->size++;
}

void insert_at_index(list_t *list, int index, int data) {
    if (index == 0) {
        insert_at_head(list, data);
    } else if (index == list->size) {
        insert_at_tail(list, data);
    } else {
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
}

void delete_at_head(list_t *list) {
    if (list->head == NULL) {
        return;
    }
    node_t *current = list->head;
    list->head = current->next;
    if (list->head == NULL) {
        list->tail = NULL;
    }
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
    list->tail = current;
    current->next = NULL;
    if (list->tail == NULL) {
        list->head = NULL;
    }
    free(current->next);
    list->size--;
}

void delete_at_index(list_t *list, int index) {
    if (index == 0) {
        delete_at_head(list);
    } else if (index == list->size - 1) {
        delete_at_tail(list);
    } else {
        node_t *current = list->head;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        node_t *next = current->next->next;
        free(current->next);
        current->next = next;
        list->size--;
    }
}

int get_size(list_t *list) {
    return list->size;
}

int get_element_at_index(list_t *list, int index) {
    if (index < 0 || index >= list->size) {
        return -1;
    }
    node_t *current = list->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->data;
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
    insert_at_index(list, 3, 4);
    insert_at_index(list, 4, 5);
    print_list(list);
    printf("Size: %d\n", get_size(list));
    printf("Element at index 2: %d\n", get_element_at_index(list, 2));
    delete_at_head(list);
    delete_at_tail(list);
    delete_at_index(list, 2);
    print_list(list);
    printf("Size: %d\n", get_size(list));
    free_list(list);
    return 0;
}