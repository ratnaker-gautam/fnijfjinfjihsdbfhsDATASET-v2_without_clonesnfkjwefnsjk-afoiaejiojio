//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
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
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void destroy_mailing_list(mailing_list_t *list) {
    while (list->head) {
        node_t *next = list->head->next;
        free(list->head->email);
        free(list->head);
        list->head = next;
    }
    free(list);
}

int add_email(mailing_list_t *list, char *email) {
    node_t *new_node = malloc(sizeof(node_t));
    if (!new_node) {
        perror("malloc");
        return -1;
    }
    new_node->email = strdup(email);
    if (!new_node->email) {
        perror("strdup");
        free(new_node);
        return -1;
    }
    new_node->next = NULL;
    if (!list->head) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
    return 0;
}

int remove_email(mailing_list_t *list, char *email) {
    node_t *current = list->head;
    node_t *previous = NULL;
    while (current) {
        if (!strcmp(current->email, email)) {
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

int send_email(mailing_list_t *list, char *subject, char *body) {
    node_t *current = list->head;
    while (current) {
        printf("To: %s\n", current->email);
        printf("Subject: %s\n", subject);
        printf("Body: %s\n", body);
        current = current->next;
    }
    return 0;
}

int main() {
    mailing_list_t *list = create_mailing_list();
    add_email(list, "user1@example.com");
    add_email(list, "user2@example.com");
    add_email(list, "user3@example.com");
    send_email(list, "Hello, world!", "This is a test email.");
    remove_email(list, "user2@example.com");
    destroy_mailing_list(list);
    return 0;
}