//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBSCRIBERS 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
} MailingList;

void initialize_subscriber(Subscriber *s) {
    strcpy(s->name, "");
    strcpy(s->email, "");
}

void initialize_mailing_list(MailingList *ml) {
    ml->num_subscribers = 0;
}

int add_subscriber(MailingList *ml, Subscriber s) {
    if (ml->num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return 0;
    }

    strcpy(ml->subscribers[ml->num_subscribers].name, s.name);
    strcpy(ml->subscribers[ml->num_subscribers].email, s.email);

    ml->num_subscribers++;

    return 1;
}

int remove_subscriber(MailingList *ml, char *email) {
    int i;

    for (i = 0; i < ml->num_subscribers; i++) {
        if (strcmp(ml->subscribers[i].email, email) == 0) {
            strcpy(ml->subscribers[i].name, "");
            strcpy(ml->subscribers[i].email, "");

            ml->num_subscribers--;

            return 1;
        }
    }

    printf("Error: Subscriber not found.\n");
    return 0;
}

int send_email(MailingList *ml, char *subject, char *message) {
    int i;

    for (i = 0; i < ml->num_subscribers; i++) {
        printf("Sending email to %s (%s)...\n", ml->subscribers[i].name, ml->subscribers[i].email);
    }

    return 1;
}

int main() {
    MailingList ml;
    Subscriber s;

    initialize_mailing_list(&ml);

    strcpy(s.name, "John Doe");
    strcpy(s.email, "johndoe@example.com");
    add_subscriber(&ml, s);

    strcpy(s.name, "Jane Smith");
    strcpy(s.email, "janesmith@example.com");
    add_subscriber(&ml, s);

    send_email(&ml, "Test Email", "This is a test email.");

    remove_subscriber(&ml, "johndoe@example.com");

    send_email(&ml, "Second Test Email", "This is another test email.");

    return 0;
}