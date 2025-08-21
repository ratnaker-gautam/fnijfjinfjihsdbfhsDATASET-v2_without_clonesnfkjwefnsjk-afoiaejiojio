//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LEN 100

// Subscriber struct
typedef struct {
    char email[MAX_EMAIL_LEN];
    int subscribed;
} Subscriber;

// Mailing list struct
typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
} MailingList;

// Function to initialize a mailing list
void init_mailing_list(MailingList *ml) {
    ml->num_subscribers = 0;
}

// Function to add a subscriber to the mailing list
void add_subscriber(MailingList *ml, char *email) {
    if (ml->num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Mailing list is full.\n");
        return;
    }

    strcpy(ml->subscribers[ml->num_subscribers].email, email);
    ml->subscribers[ml->num_subscribers].subscribed = 1;
    ml->num_subscribers++;
}

// Function to remove a subscriber from the mailing list
void remove_subscriber(MailingList *ml, char *email) {
    int i;

    for (i = 0; i < ml->num_subscribers; i++) {
        if (strcmp(ml->subscribers[i].email, email) == 0) {
            ml->subscribers[i].subscribed = 0;
            break;
        }
    }
}

// Function to send an email to all subscribed subscribers
void send_email(MailingList *ml, char *subject, char *message) {
    int i;

    for (i = 0; i < ml->num_subscribers; i++) {
        if (ml->subscribers[i].subscribed) {
            printf("Sending email to %s...\n", ml->subscribers[i].email);
        }
    }
}

// Function to print the mailing list
void print_mailing_list(MailingList *ml) {
    int i;

    for (i = 0; i < ml->num_subscribers; i++) {
        printf("%s - subscribed: %d\n", ml->subscribers[i].email, ml->subscribers[i].subscribed);
    }
}

int main() {
    MailingList ml;
    init_mailing_list(&ml);

    add_subscriber(&ml, "john@example.com");
    add_subscriber(&ml, "jane@example.com");

    print_mailing_list(&ml);

    remove_subscriber(&ml, "john@example.com");

    print_mailing_list(&ml);

    send_email(&ml, "Test Email", "This is a test email!");

    return 0;
}