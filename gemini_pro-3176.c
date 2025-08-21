//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char *email;
    struct node *next;
} node_t;

typedef struct list {
    node_t *head;
    node_t *tail;
    int size;
} list_t;

void list_init(list_t *list) {
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void list_destroy(list_t *list) {
    node_t *current = list->head;
    while (current != NULL) {
        node_t *next = current->next;
        free(current->email);
        free(current);
        current = next;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

int list_add(list_t *list, char *email) {
    node_t *new_node = malloc(sizeof(node_t));
    if (new_node == NULL) {
        return -1;
    }
    new_node->email = strdup(email);
    if (new_node->email == NULL) {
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

int list_remove(list_t *list, char *email) {
    node_t *current = list->head;
    node_t *previous = NULL;
    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            if (current == list->tail) {
                list->tail = previous;
            }
            free(current->email);
            free(current);
            list->size--;
            return 0;
        }
        previous = current;
        current = current->next;
    }
    return -1;
}

int list_find(list_t *list, char *email) {
    node_t *current = list->head;
    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void list_print(list_t *list) {
    node_t *current = list->head;
    while (current != NULL) {
        printf("%s\n", current->email);
        current = current->next;
    }
}

int main() {
    list_t list;
    list_init(&list);

    // Add some emails to the list
    list_add(&list, "john@example.com");
    list_add(&list, "jane@example.com");
    list_add(&list, "bob@example.com");

    // Print the list
    list_print(&list);

    // Remove an email from the list
    list_remove(&list, "bob@example.com");

    // Print the list again
    list_print(&list);

    // Check if an email is in the list
    if (list_find(&list, "jane@example.com")) {
        printf("jane@example.com is in the list\n");
    } else {
        printf("jane@example.com is not in the list\n");
    }

    // Destroy the list
    list_destroy(&list);

    return 0;
}