//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// A node in the mailing list
typedef struct node {
    char *email;
    struct node *next;
} node_t;

// The mailing list itself
typedef struct {
    node_t *head;
    node_t *tail;
    uint32_t size;
} mailing_list_t;

// Create a new mailing list
mailing_list_t *mailing_list_new() {
    mailing_list_t *list = malloc(sizeof(mailing_list_t));
    if (!list) {
        return NULL;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return list;
}

// Free a mailing list
void mailing_list_free(mailing_list_t *list) {
    if (!list) {
        return;
    }

    node_t *current = list->head;
    while (current) {
        node_t *next = current->next;
        free(current->email);
        free(current);
        current = next;
    }

    free(list);
}

// Add an email to the mailing list
int mailing_list_add(mailing_list_t *list, const char *email) {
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

// Remove an email from the mailing list
int mailing_list_remove(mailing_list_t *list, const char *email) {
    if (!list || !email) {
        return -1;
    }

    node_t *current = list->head;
    node_t *previous = NULL;

    while (current) {
        if (strcmp(current->email, email) == 0) {
            if (previous) {
                previous->next = current->next;
            } else {
                list->head = current->next;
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

// Send an email to everyone on the mailing list
int mailing_list_send_email(mailing_list_t *list, const char *subject, const char *body) {
    if (!list || !subject || !body) {
        return -1;
    }

    node_t *current = list->head;
    while (current) {
        // Send the email to the current email address
        // ...

        current = current->next;
    }

    return 0;
}

// Print the mailing list to the console
void mailing_list_print(mailing_list_t *list) {
    if (!list) {
        return;
    }

    node_t *current = list->head;
    while (current) {
        printf("%s\n", current->email);
        current = current->next;
    }
}

// Main function
int main() {
    // Create a new mailing list
    mailing_list_t *list = mailing_list_new();

    // Add some emails to the mailing list
    mailing_list_add(list, "john@example.com");
    mailing_list_add(list, "jane@example.com");
    mailing_list_add(list, "bill@example.com");

    // Print the mailing list
    mailing_list_print(list);

    // Send an email to everyone on the mailing list
    mailing_list_send_email(list, "Hello world", "This is a test email.");

    // Remove an email from the mailing list
    mailing_list_remove(list, "bill@example.com");

    // Print the mailing list again
    mailing_list_print(list);

    // Free the mailing list
    mailing_list_free(list);

    return 0;
}