//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the subscriber structure
typedef struct {
    char name[50];
    char email[100];
} Subscriber;

// Define the mailing list structure
typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
} MailingList;

// Function to initialize a mailing list
void init_mailing_list(MailingList *list) {
    list->num_subscribers = 0;
}

// Function to add a subscriber to the mailing list
void add_subscriber(MailingList *list, char *name, char *email) {
    if (list->num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Mailing list is full.\n");
        return;
    }

    strcpy(list->subscribers[list->num_subscribers].name, name);
    strcpy(list->subscribers[list->num_subscribers].email, email);

    list->num_subscribers++;
}

// Function to remove a subscriber from the mailing list
void remove_subscriber(MailingList *list, char *email) {
    int i;

    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            memmove(&list->subscribers[i], &list->subscribers[i+1], sizeof(Subscriber) * (list->num_subscribers - i - 1));
            list->num_subscribers--;
            return;
        }
    }

    printf("Error: Subscriber not found.\n");
}

// Function to send an email to all subscribers
void send_email(MailingList *list, char *subject, char *message) {
    int i;

    for (i = 0; i < list->num_subscribers; i++) {
        printf("Sending email to %s (%s)...\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

// Main function
int main() {
    MailingList mailing_list;
    init_mailing_list(&mailing_list);

    add_subscriber(&mailing_list, "John Doe", "john@example.com");
    add_subscriber(&mailing_list, "Jane Doe", "jane@example.com");

    send_email(&mailing_list, "Test Email", "This is a test email.");

    remove_subscriber(&mailing_list, "john@example.com");

    send_email(&mailing_list, "Another Test Email", "This is another test email.");

    return 0;
}