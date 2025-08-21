//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 200
#define MAX_MESSAGE_LEN 1000

// Struct to hold subscriber info
typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} subscriber;

// Struct to hold mailing list info
typedef struct {
    int num_subscribers;
    subscriber *subscribers;
} mailing_list;

// Function prototypes
int add_subscriber(mailing_list *list, char *name, char *email);
int remove_subscriber(mailing_list *list, char *email);
int send_mail(mailing_list *list, char *subject, char *message);

int main() {
    mailing_list list;
    list.num_subscribers = 0;
    list.subscribers = NULL;

    // Add some subscribers
    add_subscriber(&list, "John Doe", "john@example.com");
    add_subscriber(&list, "Jane Smith", "jane@example.com");

    // Remove a subscriber
    remove_subscriber(&list, "john@example.com");

    // Send an email
    send_mail(&list, "Test Email", "Hello World!");

    return 0;
}

int add_subscriber(mailing_list *list, char *name, char *email) {
    subscriber *new_subscriber = (subscriber *) malloc(sizeof(subscriber));
    if (new_subscriber == NULL) {
        printf("Error: Unable to allocate memory.\n");
        return -1;
    }

    strncpy(new_subscriber->name, name, MAX_NAME_LEN);
    strncpy(new_subscriber->email, email, MAX_EMAIL_LEN);

    list->subscribers = (subscriber *) realloc(list->subscribers, sizeof(subscriber) * (list->num_subscribers + 1));
    if (list->subscribers == NULL) {
        printf("Error: Unable to allocate memory.\n");
        free(new_subscriber);
        return -1;
    }

    list->subscribers[list->num_subscribers] = *new_subscriber;
    free(new_subscriber);

    list->num_subscribers++;

    return 0;
}

int remove_subscriber(mailing_list *list, char *email) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            list->subscribers[i] = list->subscribers[list->num_subscribers - 1];
            list->num_subscribers--;

            list->subscribers = (subscriber *) realloc(list->subscribers, sizeof(subscriber) * list->num_subscribers);

            return 0;
        }
    }

    printf("Error: Subscriber not found.\n");
    return -1;
}

int send_mail(mailing_list *list, char *subject, char *message) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        printf("Sending email to %s (%s)\n", list->subscribers[i].name, list->subscribers[i].email);
    }

    return 0;
}