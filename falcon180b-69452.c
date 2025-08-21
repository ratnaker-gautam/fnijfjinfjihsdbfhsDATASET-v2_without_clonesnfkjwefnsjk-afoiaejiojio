//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

void addSubscriber(Subscriber* subscribers, int numSubscribers, char name[], char email[]) {
    if (numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }
    strncpy(subscribers[numSubscribers].name, name, MAX_NAME_LENGTH);
    strncpy(subscribers[numSubscribers].email, email, MAX_EMAIL_LENGTH);
    numSubscribers++;
}

void removeSubscriber(Subscriber* subscribers, int numSubscribers, char name[], char email[]) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].name, name) == 0 && strcmp(subscribers[i].email, email) == 0) {
            subscribers[i].name[0] = '\0';
            subscribers[i].email[0] = '\0';
            numSubscribers--;
            return;
        }
    }
    printf("Error: Subscriber not found.\n");
}

void sendEmail(Subscriber* subscribers, int numSubscribers, char subject[], char message[]) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (subscribers[i].name[0]!= '\0' && subscribers[i].email[0]!= '\0') {
            printf("Sending email to %s (%s)\n", subscribers[i].name, subscribers[i].email);
        }
    }
}

int main() {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    addSubscriber(subscribers, numSubscribers, "John Doe", "johndoe@example.com");
    addSubscriber(subscribers, numSubscribers, "Jane Doe", "janedoe@example.com");
    addSubscriber(subscribers, numSubscribers, "Bob Smith", "bobsmith@example.com");

    sendEmail(subscribers, numSubscribers, "Test Email", "Hello World!");

    removeSubscriber(subscribers, numSubscribers, "John Doe", "johndoe@example.com");

    sendEmail(subscribers, numSubscribers, "Another Test Email", "Hello Again!");

    return 0;
}