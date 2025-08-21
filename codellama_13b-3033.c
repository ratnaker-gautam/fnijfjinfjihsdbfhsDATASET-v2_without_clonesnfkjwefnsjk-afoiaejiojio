//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: creative
// mailing_list.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LEN 100

struct subscriber {
    char name[MAX_EMAIL_LEN];
    char email[MAX_EMAIL_LEN];
};

struct mailing_list {
    struct subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
};

void add_subscriber(struct mailing_list *list, char *name, char *email) {
    if (list->num_subscribers < MAX_SUBSCRIBERS) {
        strcpy(list->subscribers[list->num_subscribers].name, name);
        strcpy(list->subscribers[list->num_subscribers].email, email);
        list->num_subscribers++;
    } else {
        printf("Mailing list is full. Cannot add more subscribers.\n");
    }
}

void remove_subscriber(struct mailing_list *list, char *name) {
    for (int i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            for (int j = i; j < list->num_subscribers - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->num_subscribers--;
            return;
        }
    }
    printf("Subscriber not found.\n");
}

void send_email(struct mailing_list *list, char *subject, char *message) {
    for (int i = 0; i < list->num_subscribers; i++) {
        printf("Sending email to %s...\n", list->subscribers[i].email);
    }
}

int main() {
    struct mailing_list list;
    list.num_subscribers = 0;

    add_subscriber(&list, "John Doe", "johndoe@example.com");
    add_subscriber(&list, "Jane Doe", "janedoe@example.com");
    add_subscriber(&list, "Jim Bob", "jimbob@example.com");

    send_email(&list, "Welcome to our mailing list!", "Hello, welcome to our mailing list!");

    remove_subscriber(&list, "Jim Bob");

    send_email(&list, "Goodbye, Jim Bob", "Sorry to see you go, Jim Bob.");

    return 0;
}