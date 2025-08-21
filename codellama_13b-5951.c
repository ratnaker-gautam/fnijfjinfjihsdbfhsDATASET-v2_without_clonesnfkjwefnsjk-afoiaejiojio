//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100

typedef struct {
    char name[50];
    char email[50];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_LIST_SIZE];
    int num_subscribers;
} MailingList;

void add_subscriber(MailingList* list, const char* name, const char* email) {
    if (list->num_subscribers >= MAX_LIST_SIZE) {
        printf("Error: List is full.\n");
        return;
    }

    strcpy(list->subscribers[list->num_subscribers].name, name);
    strcpy(list->subscribers[list->num_subscribers].email, email);
    list->num_subscribers++;
}

void remove_subscriber(MailingList* list, const char* name) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            list->num_subscribers--;
            memmove(&list->subscribers[i], &list->subscribers[i+1], sizeof(Subscriber) * (list->num_subscribers - i));
            break;
        }
    }

    if (i == list->num_subscribers) {
        printf("Error: Subscriber not found.\n");
    }
}

void send_newsletter(MailingList* list, const char* message) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        printf("Sending newsletter to %s (%s)...\n", list->subscribers[i].name, list->subscribers[i].email);
        // send email
    }
}

int main() {
    MailingList list;
    list.num_subscribers = 0;

    add_subscriber(&list, "John", "john@example.com");
    add_subscriber(&list, "Jane", "jane@example.com");
    add_subscriber(&list, "Bob", "bob@example.com");

    remove_subscriber(&list, "Jane");

    send_newsletter(&list, "Hello, everyone! This is a newsletter.");

    return 0;
}