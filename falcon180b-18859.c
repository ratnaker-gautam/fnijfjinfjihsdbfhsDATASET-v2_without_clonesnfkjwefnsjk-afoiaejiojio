//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100

typedef struct subscriber {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_EMAIL_LENGTH];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers;

void add_subscriber(Subscriber* new_subscriber) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].email, new_subscriber->email);
    strcpy(subscribers[num_subscribers].name, new_subscriber->name);

    num_subscribers++;
}

void remove_subscriber(char* email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            memset(&subscribers[i], 0, sizeof(Subscriber));
            num_subscribers--;
            printf("Subscriber %s removed from the list.\n", email);
            return;
        }
    }

    printf("Subscriber not found in the list.\n");
}

void send_email(char* email, char* message) {
    printf("Sending email to %s:\n%s\n", email, message);
}

void send_to_all_subscribers(char* message) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        send_email(subscribers[i].email, message);
    }
}

int main() {
    add_subscriber(&(Subscriber){ "john@example.com", "John Doe" });
    add_subscriber(&(Subscriber){ "jane@example.com", "Jane Doe" });

    remove_subscriber("john@example.com");

    send_to_all_subscribers("Hello, world!");

    return 0;
}