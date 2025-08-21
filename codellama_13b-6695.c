//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100

struct subscriber {
    char name[50];
    char email[50];
};

struct mailing_list {
    struct subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
};

void add_subscriber(struct mailing_list *list, char *name, char *email) {
    if (list->num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Mailing list is full.\n");
        return;
    }

    strcpy(list->subscribers[list->num_subscribers].name, name);
    strcpy(list->subscribers[list->num_subscribers].email, email);
    list->num_subscribers++;
}

void remove_subscriber(struct mailing_list *list, char *name) {
    int i;

    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            list->num_subscribers--;
            memmove(&list->subscribers[i], &list->subscribers[i + 1], (list->num_subscribers - i) * sizeof(struct subscriber));
            break;
        }
    }
}

void send_mailing_list(struct mailing_list *list, char *subject, char *message) {
    int i;

    for (i = 0; i < list->num_subscribers; i++) {
        printf("Sending email to %s: %s\n", list->subscribers[i].email, message);
    }
}

int main() {
    struct mailing_list list;

    list.num_subscribers = 0;

    add_subscriber(&list, "John Doe", "john.doe@example.com");
    add_subscriber(&list, "Jane Doe", "jane.doe@example.com");
    add_subscriber(&list, "Bob Smith", "bob.smith@example.com");

    remove_subscriber(&list, "John Doe");

    send_mailing_list(&list, "Test Mailing List", "This is a test message.");

    return 0;
}