//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 256

typedef struct node {
    char *data;
    struct node *next;
} node_t;

typedef struct list {
    node_t *head;
    node_t *tail;
    int size;
} list_t;

list_t *create_list() {
    list_t *list = (list_t *)malloc(sizeof(list_t));
    if (list == NULL) {
        return NULL;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return list;
}

void destroy_list(list_t *list) {
    if (list == NULL) {
        return;
    }

    node_t *current = list->head;
    while (current != NULL) {
        node_t *next = current->next;
        free(current->data);
        free(current);
        current = next;
    }

    free(list);
}

int add_to_list(list_t *list, char *data) {
    if (list == NULL || data == NULL) {
        return -1;
    }

    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    if (new_node == NULL) {
        return -1;
    }

    new_node->data = strdup(data);
    if (new_node->data == NULL) {
        free(new_node);
        return -1;
    }

    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }

    list->size++;

    return 0;
}

void print_list(list_t *list) {
    if (list == NULL) {
        return;
    }

    node_t *current = list->head;
    while (current != NULL) {
        printf("%s\n", current->data);
        current = current->next;
    }
}

int main() {
    list_t *list = create_list();
    if (list == NULL) {
        return EXIT_FAILURE;
    }

    char *data[] = {"Hello", "World", "!", "This", "is", "a", "test"};
    for (int i = 0; i < 7; i++) {
        if (add_to_list(list, data[i]) != 0) {
            destroy_list(list);
            return EXIT_FAILURE;
        }
    }

    print_list(list);

    destroy_list(list);

    return EXIT_SUCCESS;
}