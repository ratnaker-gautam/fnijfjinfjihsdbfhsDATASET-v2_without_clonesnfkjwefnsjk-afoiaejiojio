//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100

// Structure to store information about a subscriber
typedef struct {
    char name[50];
    char email[50];
} Subscriber;

// Structure to store information about a mailing list
typedef struct {
    char name[50];
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
} MailingList;

// Function to add a subscriber to a mailing list
void add_subscriber(MailingList *list, Subscriber subscriber) {
    list->subscribers[list->num_subscribers] = subscriber;
    list->num_subscribers++;
}

// Function to remove a subscriber from a mailing list
void remove_subscriber(MailingList *list, char *name) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            list->subscribers[i] = list->subscribers[list->num_subscribers - 1];
            list->num_subscribers--;
            return;
        }
    }
}

// Function to send a message to all subscribers on a mailing list
void send_message(MailingList *list, char *message) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        printf("%s: %s\n", list->subscribers[i].name, message);
    }
}

int main() {
    MailingList list;
    strcpy(list.name, "My Mailing List");
    list.num_subscribers = 0;

    Subscriber subscriber1;
    strcpy(subscriber1.name, "John Doe");
    strcpy(subscriber1.email, "johndoe@example.com");
    add_subscriber(&list, subscriber1);

    Subscriber subscriber2;
    strcpy(subscriber2.name, "Jane Doe");
    strcpy(subscriber2.email, "janedoe@example.com");
    add_subscriber(&list, subscriber2);

    send_message(&list, "Hello, everyone!");

    remove_subscriber(&list, "Jane Doe");

    send_message(&list, "Hello, everyone again!");

    return 0;
}