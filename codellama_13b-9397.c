//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: single-threaded
// mailing_list.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 256

struct subscriber {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
};

struct mailing_list {
    struct subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
};

int add_subscriber(struct mailing_list *list, const char *name, const char *email) {
    if (list->num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Mailing list is full. Unable to add subscriber.\n");
        return 1;
    }

    struct subscriber *subscriber = &list->subscribers[list->num_subscribers];
    strcpy(subscriber->name, name);
    strcpy(subscriber->email, email);
    list->num_subscribers++;

    return 0;
}

int remove_subscriber(struct mailing_list *list, const char *name) {
    for (int i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            list->num_subscribers--;
            for (int j = i; j < list->num_subscribers; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            return 0;
        }
    }

    printf("Subscriber not found.\n");
    return 1;
}

int send_email(struct mailing_list *list, const char *subject, const char *body) {
    for (int i = 0; i < list->num_subscribers; i++) {
        printf("Sending email to %s (%s)\n", list->subscribers[i].name, list->subscribers[i].email);
    }
    return 0;
}

int main() {
    struct mailing_list list;
    list.num_subscribers = 0;

    add_subscriber(&list, "John Doe", "johndoe@example.com");
    add_subscriber(&list, "Jane Doe", "janedoe@example.com");
    add_subscriber(&list, "Bob Smith", "bobsmith@example.com");

    remove_subscriber(&list, "Jane Doe");

    send_email(&list, "Test Email", "This is a test email.");

    return 0;
}