//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100

struct subscriber {
    char name[50];
    char email[100];
};

void add_subscriber(struct subscriber* subscribers, int num_subscribers, char* name, char* email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Sorry, the mailing list is full!\n");
        return;
    }

    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

void remove_subscriber(struct subscriber* subscribers, int num_subscribers, char* email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            memmove(&subscribers[i], &subscribers[i + 1], sizeof(struct subscriber) * (num_subscribers - i - 1));
            num_subscribers--;
            printf("Subscriber removed successfully!\n");
            return;
        }
    }

    printf("Subscriber not found.\n");
}

void send_email(struct subscriber* subscribers, int num_subscribers, char* subject, char* message) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("Sending email to %s (%s)...\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    struct subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers = 0;

    add_subscriber(subscribers, num_subscribers, "Alice", "alice@example.com");
    add_subscriber(subscribers, num_subscribers, "Bob", "bob@example.com");

    send_email(subscribers, num_subscribers, "Hello from the mailing list!", "This is a test message.");

    remove_subscriber(subscribers, num_subscribers, "alice@example.com");

    send_email(subscribers, num_subscribers, "Goodbye Alice!", "We'll miss you!");

    return 0;
}