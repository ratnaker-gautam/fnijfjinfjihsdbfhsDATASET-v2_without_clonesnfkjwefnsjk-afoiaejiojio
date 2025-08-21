//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

void addSubscriber(Subscriber* subscribers, int numSubscribers, char* name, char* email) {
    if (numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strncpy(subscribers[numSubscribers].name, name, MAX_NAME_LENGTH);
    strncpy(subscribers[numSubscribers].email, email, MAX_EMAIL_LENGTH);

    numSubscribers++;
}

void removeSubscriber(Subscriber* subscribers, int numSubscribers, char* email) {
    int i;

    for (i = 0; i < numSubscribers; i++) {
        if (!strcmp(subscribers[i].email, email)) {
            memmove(&subscribers[i], &subscribers[i+1], sizeof(Subscriber) * (numSubscribers - i - 1));
            numSubscribers--;
            break;
        }
    }
}

void sendEmail(Subscriber* subscribers, int numSubscribers, char* subject, char* message) {
    int i;

    for (i = 0; i < numSubscribers; i++) {
        printf("Sending email to %s (%s)...\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    addSubscriber(subscribers, numSubscribers, "John Doe", "johndoe@example.com");
    addSubscriber(subscribers, numSubscribers, "Jane Smith", "janesmith@example.com");

    sendEmail(subscribers, numSubscribers, "Test Email", "This is a test email.");

    removeSubscriber(subscribers, numSubscribers, "johndoe@example.com");

    sendEmail(subscribers, numSubscribers, "Another Test Email", "This is another test email.");

    return 0;
}