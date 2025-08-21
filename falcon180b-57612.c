//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    int subscribed;
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char* email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strncpy(subscribers[num_subscribers].email, email, MAX_EMAIL_LENGTH);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;
}

void remove_subscriber(char* email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            subscribers[i].subscribed = 0;
            return;
        }
    }

    printf("Error: Subscriber not found.\n");
}

void send_email(char* subject, char* body) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (subscribers[i].subscribed) {
            printf("Sending email to %s...\n", subscribers[i].email);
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