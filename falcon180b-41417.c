//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char email[MAX_EMAIL_LENGTH];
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
    for (int i = 0; i < num_subscribers; i++) {
        if (subscribers[i].subscribed) {
            printf("Sending to %s...\n", subscribers[i].email);
        }
    }
}

int main() {
    add_subscriber("example@example.com");
    add_subscriber("test@test.com");

    send_email("Test Email", "This is a test email.");

    remove_subscriber("example@example.com");

    send_email("Another Test Email", "This is another test email.");

    return 0;
}