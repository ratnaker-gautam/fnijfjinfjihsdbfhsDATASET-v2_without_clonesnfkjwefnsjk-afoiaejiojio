//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: safe
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct node {
    char *email;
    struct node *next;
} node_t;

typedef struct mailing_list {
    node_t *head;
    node_t *tail;
    int size;
} mailing_list_t;

mailing_list_t *create_mailing_list() {
    mailing_list_t *list = malloc(sizeof(mailing_list_t));
    if (!list) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void free_mailing_list(mailing_list_t *list) {
    node_t *current = list->head;
    while (current) {
        node_t *next = current->next;
        free(current->email);
        free(current);
        current = next;
    }
    free(list);
}

int add_email_to_mailing_list(mailing_list_t *list, char *email) {
    if (!list || !email) {
        return -1;
    }
    node_t *new_node = malloc(sizeof(node_t));
    if (!new_node) {
        return -1;
    }
    new_node->email = strdup(email);
    if (!new_node->email) {
        free(new_node);
        return -1;
    }
    new_node->next = NULL;
    if (!list->head) {
        list->head = new_node;
    } else {
        list->tail->next = new_node;
    }
    list->tail = new_node;
    list->size++;
    return 0;
}

int remove_email_from_mailing_list(mailing_list_t *list, char *email) {
    if (!list || !email) {
        return -1;
    }
    node_t *current = list->head;
    node_t *previous = NULL;
    while (current) {
        if (strcmp(current->email, email) == 0) {
            if (!previous) {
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

int send_email_to_mailing_list(mailing_list_t *list, char *subject, char *body) {
    if (!list || !subject || !body) {
        return -1;
    }
    node_t *current = list->head;
    while (current) {
        // Send email to current->email with subject and body
        // ...
        current = current->next;
    }
    return 0;
}

int main() {
    mailing_list_t *list = create_mailing_list();
    if (!list) {
        return -1;
    }
    add_email_to_mailing_list(list, "john@example.com");
    add_email_to_mailing_list(list, "jane@example.com");
    add_email_to_mailing_list(list, "bob@example.com");
    send_email_to_mailing_list(list, "Hello", "This is a test email.");
    remove_email_from_mailing_list(list, "bob@example.com");
    free_mailing_list(list);
    return 0;
}