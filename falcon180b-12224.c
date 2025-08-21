//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber *subscribers;
    int num_subscribers;
} MailingList;

int compare_name(const void *a, const void *b) {
    return strcasecmp(*(char **)a, *(char **)b);
}

int compare_email(const void *a, const void *b) {
    return strcasecmp(*(char **)a, *(char **)b);
}

void add_subscriber(MailingList *list, char *name, char *email) {
    Subscriber *new_subscriber = malloc(sizeof(Subscriber));
    if (new_subscriber == NULL) {
        printf("Error: Unable to allocate memory.\n");
        exit(1);
    }
    strcpy(new_subscriber->name, name);
    strcpy(new_subscriber->email, email);
    list->subscribers = realloc(list->subscribers, sizeof(Subscriber) * (list->num_subscribers + 1));
    if (list->subscribers == NULL) {
        printf("Error: Unable to allocate memory.\n");
        exit(1);
    }
    list->subscribers[list->num_subscribers] = *new_subscriber;
    list->num_subscribers++;
}

void remove_subscriber(MailingList *list, char *email) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            list->subscribers[i] = list->subscribers[list->num_subscribers - 1];
            list->num_subscribers--;
            list->subscribers = realloc(list->subscribers, sizeof(Subscriber) * list->num_subscribers);
            break;
        }
    }
}

void sort_subscribers(MailingList *list) {
    qsort(list->subscribers, list->num_subscribers, sizeof(Subscriber), compare_name);
}

void send_email(MailingList *list, char *subject, char *message) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        printf("Sending email to %s (%s)\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

int main() {
    MailingList list;
    list.subscribers = NULL;
    list.num_subscribers = 0;

    add_subscriber(&list, "John Doe", "johndoe@example.com");
    add_subscriber(&list, "Jane Doe", "janedoe@example.com");
    add_subscriber(&list, "Bob Smith", "bobsmith@example.com");

    sort_subscribers(&list);

    send_email(&list, "Test Email", "This is a test email.");

    remove_subscriber(&list, "janedoe@example.com");

    send_email(&list, "Another Test Email", "This is another test email.");

    return 0;
}