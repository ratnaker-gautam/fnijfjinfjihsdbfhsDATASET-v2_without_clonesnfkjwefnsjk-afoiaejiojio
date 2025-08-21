//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 50

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    int subscribed;
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers;

void add_subscriber(char* email) {
    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;
}

int find_subscriber(char* email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

void remove_subscriber(char* email) {
    int index = find_subscriber(email);
    if (index!= -1) {
        subscribers[index].subscribed = 0;
    }
}

void send_email(char* email, char* subject, char* body) {
    if (subscribers[find_subscriber(email)].subscribed) {
        printf("Sending email to %s...\n", email);
    } else {
        printf("Subscriber %s is not subscribed.\n", email);
    }
}

int main() {
    add_subscriber("john@example.com");
    add_subscriber("jane@example.com");

    send_email("john@example.com", "Test email", "Hello, John!");
    send_email("jane@example.com", "Test email", "Hello, Jane!");

    remove_subscriber("john@example.com");

    send_email("john@example.com", "Test email", "Hello, John!");
    send_email("jane@example.com", "Test email", "Hello, Jane!");

    return 0;
}