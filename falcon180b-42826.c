//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define MAX_EMAIL 100
#define MAX_SUBJECT 100

typedef struct {
    char name[MAX_NAME];
    char email[MAX_EMAIL];
} subscriber;

typedef struct {
    char subject[MAX_SUBJECT];
    char message[1000];
    int num_subscribers;
    subscriber *subscribers;
} mailing_list;

void add_subscriber(mailing_list *list, char *name, char *email) {
    subscriber *new_subscriber = (subscriber *)malloc(sizeof(subscriber));
    strcpy(new_subscriber->name, name);
    strcpy(new_subscriber->email, email);
    list->num_subscribers++;
    list->subscribers = (subscriber *)realloc(list->subscribers, list->num_subscribers * sizeof(subscriber));
    list->subscribers[list->num_subscribers - 1] = *new_subscriber;
}

void remove_subscriber(mailing_list *list, char *email) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            list->num_subscribers--;
            list->subscribers = (subscriber *)realloc(list->subscribers, list->num_subscribers * sizeof(subscriber));
            memmove(&list->subscribers[i], &list->subscribers[i + 1], (list->num_subscribers - i - 1) * sizeof(subscriber));
        }
    }
}

void send_message(mailing_list *list) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        printf("Sending message to %s (%s)\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

int main() {
    mailing_list list;
    strcpy(list.subject, "Test Message");
    strcpy(list.message, "Hello World!");
    add_subscriber(&list, "John Doe", "john@example.com");
    add_subscriber(&list, "Jane Doe", "jane@example.com");
    send_message(&list);
    remove_subscriber(&list, "john@example.com");
    send_message(&list);
    return 0;
}