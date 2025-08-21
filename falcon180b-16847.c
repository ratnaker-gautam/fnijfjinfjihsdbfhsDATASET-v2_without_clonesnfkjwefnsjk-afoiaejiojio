//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

void addSubscriber(Subscriber *subscribers, int numSubscribers, char *name, char *email) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Subscriber with email %s already exists.\n", email);
            return;
        }
    }
    strcpy(subscribers[numSubscribers].name, name);
    strcpy(subscribers[numSubscribers].email, email);
    numSubscribers++;
}

void removeSubscriber(Subscriber *subscribers, int numSubscribers, char *email) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            memmove(&subscribers[i], &subscribers[i+1], sizeof(Subscriber) * (numSubscribers - i - 1));
            numSubscribers--;
            return;
        }
    }
    printf("Subscriber with email %s not found.\n", email);
}

void sendEmail(Subscriber *subscribers, int numSubscribers, char *subject, char *message) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        printf("Sending email to %s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    addSubscriber(subscribers, numSubscribers, "John Doe", "john.doe@example.com");
    addSubscriber(subscribers, numSubscribers, "Jane Doe", "jane.doe@example.com");

    sendEmail(subscribers, numSubscribers, "Test Email", "This is a test email.");

    removeSubscriber(subscribers, numSubscribers, "john.doe@example.com");

    sendEmail(subscribers, numSubscribers, "Another Test Email", "This is another test email.");

    return 0;
}