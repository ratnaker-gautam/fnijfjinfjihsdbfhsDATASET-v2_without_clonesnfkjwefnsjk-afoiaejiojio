//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct _node {
    char *data;
    struct _node *next;
} node_t;

typedef struct _list {
    node_t *head;
    node_t *tail;
    int size;
} list_t;

list_t *create_list() {
    list_t *list = malloc(sizeof(list_t));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void destroy_list(list_t *list) {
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
    node_t *new_node = malloc(sizeof(node_t));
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

char *get_from_list(list_t *list, int index) {
    if (index < 0 || index >= list->size) {
        return NULL;
    }
    node_t *current = list->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->data;
}

int main() {
    list_t *list = create_list();
    if (list == NULL) {
        printf("Error creating list.\n");
        return -1;
    }

    char *data[] = {"Hello", "World", "This", "Is", "A", "List", "Of", "Words"};
    for (int i = 0; i < 8; i++) {
        if (add_to_list(list, data[i]) != 0) {
            printf("Error adding to list.\n");
            destroy_list(list);
            return -1;
        }
    }

    for (int i = 0; i < list->size; i++) {
        printf("%s\n", get_from_list(list, i));
    }

    destroy_list(list);
    return 0;
}