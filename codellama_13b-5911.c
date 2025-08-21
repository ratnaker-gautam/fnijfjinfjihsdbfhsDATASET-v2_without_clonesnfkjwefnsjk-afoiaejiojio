//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100
#define MAX_NAME_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_LIST_SIZE];
    int num_subscribers;
} MailingList;

void print_subscribers(MailingList *list) {
    for (int i = 0; i < list->num_subscribers; i++) {
        printf("%s <%s>\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

void add_subscriber(MailingList *list, char *name, char *email) {
    if (list->num_subscribers < MAX_LIST_SIZE) {
        strcpy(list->subscribers[list->num_subscribers].name, name);
        strcpy(list->subscribers[list->num_subscribers].email, email);
        list->num_subscribers++;
    }
}

void remove_subscriber(MailingList *list, char *name) {
    for (int i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            for (int j = i; j < list->num_subscribers - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->num_subscribers--;
            break;
        }
    }
}

void send_email(MailingList *list, char *subject, char *body) {
    for (int i = 0; i < list->num_subscribers; i++) {
        // Send email to each subscriber
    }
}

int main() {
    MailingList list;
    list.num_subscribers = 0;

    // Add some subscribers
    add_subscriber(&list, "Alice", "alice@example.com");
    add_subscriber(&list, "Bob", "bob@example.com");
    add_subscriber(&list, "Charlie", "charlie@example.com");

    // Print all subscribers
    print_subscribers(&list);

    // Remove a subscriber
    remove_subscriber(&list, "Bob");

    // Send an email to all subscribers
    send_email(&list, "Hello, Subscribers!", "How are you?");

    return 0;
}