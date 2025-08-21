//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char *email;
    struct node *next;
};

struct mailing_list {
    struct node *head;
    struct node *tail;
    int size;
};

struct mailing_list *create_mailing_list() {
    struct mailing_list *list = malloc(sizeof(struct mailing_list));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void destroy_mailing_list(struct mailing_list *list) {
    struct node *current = list->head;
    while (current != NULL) {
        struct node *next = current->next;
        free(current->email);
        free(current);
        current = next;
    }
    free(list);
}

int add_email_to_mailing_list(struct mailing_list *list, char *email) {
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) {
        return -1;
    }
    new_node->email = strdup(email);
    if (new_node->email == NULL) {
        free(new_node);
        return -1;
    }
    new_node->next = NULL;
    if (list->tail == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
    return 0;
}

int remove_email_from_mailing_list(struct mailing_list *list, char *email) {
    struct node *current = list->head;
    struct node *previous = NULL;
    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            if (previous == NULL) {
                list->head = current->next;
                if (list->head == NULL) {
                    list->tail = NULL;
                }
            } else {
                previous->next = current->next;
                if (current == list->tail) {
                    list->tail = previous;
                }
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

int send_email_to_mailing_list(struct mailing_list *list, char *subject, char *message) {
    struct node *current = list->head;
    while (current != NULL) {
        // Send the email to the current email address.
        printf("Sending email to %s\n", current->email);
        current = current->next;
    }
    return 0;
}

int main() {
    struct mailing_list *list = create_mailing_list();
    if (list == NULL) {
        return 1;
    }

    // Add some emails to the mailing list.
    add_email_to_mailing_list(list, "john@example.com");
    add_email_to_mailing_list(list, "jane@example.com");
    add_email_to_mailing_list(list, "bob@example.com");

    // Send an email to the mailing list.
    send_email_to_mailing_list(list, "Hello, world!", "This is a test email.");

    // Remove an email from the mailing list.
    remove_email_from_mailing_list(list, "bob@example.com");

    // Send another email to the mailing list.
    send_email_to_mailing_list(list, "Goodbye, world!", "This is a test email.");

    // Destroy the mailing list.
    destroy_mailing_list(list);

    return 0;
}