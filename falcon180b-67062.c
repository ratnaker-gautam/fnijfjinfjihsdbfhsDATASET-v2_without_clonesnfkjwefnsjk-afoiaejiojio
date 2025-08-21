//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LEN 100

typedef struct subscriber {
    char email[MAX_EMAIL_LEN];
    int subscribed;
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char* email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Subscriber already exists.\n");
            return;
        }
    }

    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;

    printf("Subscriber added.\n");
}

void remove_subscriber(char* email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            subscribers[i].subscribed = 0;

            printf("Subscriber removed.\n");
            return;
        }
    }

    printf("Subscriber not found.\n");
}

void send_email(char* subject, char* body) {
    printf("Sending email...\n");
}

void list_subscribers() {
    printf("Subscribers:\n");
    for (int i = 0; i < num_subscribers; i++) {
        printf("%s - %s\n", subscribers[i].email, subscribers[i].subscribed? "Subscribed" : "Unsubscribed");
    }
}

int main() {
    add_subscriber("example@example.com");
    add_subscriber("another@example.com");

    list_subscribers();

    remove_subscriber("example@example.com");

    list_subscribers();

    send_email("Test Email", "This is a test email.");

    return 0;
}