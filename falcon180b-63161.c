//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 100

// Subscriber structure
typedef struct {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

// Function prototypes
void addSubscriber(Subscriber *subscribers, int numSubscribers, char *name, char *email);
void removeSubscriber(Subscriber *subscribers, int numSubscribers, char *email);
void sendEmail(Subscriber *subscribers, int numSubscribers, char *subject, char *message);

int main() {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    // Add some subscribers
    addSubscriber(subscribers, numSubscribers, "John Doe", "johndoe@example.com");
    addSubscriber(subscribers, numSubscribers, "Jane Doe", "janedoe@example.com");

    // Remove a subscriber
    removeSubscriber(subscribers, numSubscribers, "johndoe@example.com");

    // Send an email
    sendEmail(subscribers, numSubscribers, "Test Email", "Hello World!");

    return 0;
}

void addSubscriber(Subscriber *subscribers, int numSubscribers, char *name, char *email) {
    if (numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strncpy(subscribers[numSubscribers].name, name, MAX_EMAIL_LENGTH);
    strncpy(subscribers[numSubscribers].email, email, MAX_EMAIL_LENGTH);

    numSubscribers++;
}

void removeSubscriber(Subscriber *subscribers, int numSubscribers, char *email) {
    int i;

    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            memmove(&subscribers[i], &subscribers[i+1], sizeof(Subscriber) * (numSubscribers - 1 - i));
            numSubscribers--;
            break;
        }
    }
}

void sendEmail(Subscriber *subscribers, int numSubscribers, char *subject, char *message) {
    int i;

    printf("Sending email to %d subscribers:\n", numSubscribers);

    for (i = 0; i < numSubscribers; i++) {
        printf("  %s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}