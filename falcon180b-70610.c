//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    int subscribed;
} Subscriber;

Subscriber subscribers[MAX_EMAILS];
int num_subscribers = 0;

void add_subscriber(char* email) {
    if (num_subscribers >= MAX_EMAILS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;
}

void remove_subscriber(char* email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            subscribers[i].subscribed = 0;
            printf("Subscriber %s removed from mailing list.\n", email);
            break;
        }
    }
}

void send_email(char* email, char* message) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (subscribers[i].subscribed && strcmp(subscribers[i].email, email) == 0) {
            printf("Email sent to %s: %s\n", email, message);
        }
    }
}

int main() {
    add_subscriber("john@example.com");
    add_subscriber("jane@example.com");

    send_email("john@example.com", "Hello John!");
    send_email("jane@example.com", "Hello Jane!");

    remove_subscriber("john@example.com");

    send_email("john@example.com", "Removed John from mailing list.");
    send_email("jane@example.com", "Hello Jane!");

    return 0;
}