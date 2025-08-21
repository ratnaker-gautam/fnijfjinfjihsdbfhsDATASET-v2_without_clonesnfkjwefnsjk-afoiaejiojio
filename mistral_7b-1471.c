//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LEN 100

typedef struct Node {
    char data[MAX_LEN];
    size_t len;
    struct Node *next;
} Node;

Node *create_node(const char *data, size_t len) {
    Node *new_node = (Node *)calloc(1, sizeof(Node));

    if (!new_node) {
        perror("calloc: failed to allocate memory");
        return NULL;
    }

    strncpy(new_node->data, data, MAX_LEN);
    new_node->len = len;

    return new_node;
}

int insert_node(Node **head, Node *new_node) {
    if (!*head) {
        *head = new_node;
        return 0;
    }

    Node *current = *head;
    while (current->next) {
        current = current->next;
    }
    current->next = new_node;

    return 0;
}

Node *delete_node(Node **head, const char *data) {
    Node *current = *head;
    Node *prev = NULL;

    while (current) {
        if (strcmp(current->data, data) == 0) {
            if (prev) {
                prev->next = current->next;
            } else {
                *head = current->next;
            }
            Node *temp = current;
            current = current->next;
            free(temp);
            return current;
        }
        prev = current;
        current = current->next;
    }

    fprintf(stderr, "Error: Data not found in the list\n");
    return NULL;
}

void free_list(Node **head) {
    Node *current = *head;
    Node *next;

    while (current) {
        next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

int main() {
    Node *head = NULL;

    if (insert_node(&head, create_node("Hello", 5))) {
        perror("Error inserting node");
        free_list(&head);
        return 1;
    }

    if (insert_node(&head, create_node("World", 5))) {
        perror("Error inserting node");
        free_list(&head);
        return 1;
    }

    printf("List: ");
    Node *current = head;
    while (current) {
        printf("%s ", current->data);
        current = current->next;
    }
    printf("\n");

    if (delete_node(&head, "World")) {
        perror("Error deleting node");
        free_list(&head);
        return 1;
    }

    printf("List after deleting 'World': ");
    current = head;
    while (current) {
        printf("%s ", current->data);
        current = current->next;
    }
    printf("\n");

    free_list(&head);

    return 0;
}