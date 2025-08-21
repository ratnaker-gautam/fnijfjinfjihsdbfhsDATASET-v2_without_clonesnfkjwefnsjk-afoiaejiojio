//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: dynamic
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

void addSubscriber(Subscriber *subscribers, int numSubscribers, char *name, char *email) {
    if (numSubscribers == MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Error: Subscriber already exists.\n");
            return;
        }
    }

    strcpy(subscribers[numSubscribers].name, name);
    strcpy(subscribers[numSubscribers].email, email);
    numSubscribers++;
}

void deleteSubscriber(Subscriber *subscribers, int numSubscribers, char *email) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            memmove(&subscribers[i], &subscribers[i+1], (numSubscribers - i - 1) * sizeof(Subscriber));
            numSubscribers--;
            break;
        }
    }
}

void sendEmail(Subscriber *subscribers, int numSubscribers, char *subject, char *message) {
    printf("Sending email to %d subscribers...\n", numSubscribers);
    printf("Subject: %s\n", subject);
    printf("Message:\n%s", message);
}

int main() {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    addSubscriber(subscribers, numSubscribers, "John Doe", "john.doe@example.com");
    addSubscriber(subscribers, numSubscribers, "Jane Doe", "jane.doe@example.com");

    sendEmail(subscribers, numSubscribers, "Test Email", "Hello, World!");

    deleteSubscriber(subscribers, numSubscribers, "john.doe@example.com");

    sendEmail(subscribers, numSubscribers, "Another Test Email", "Goodbye, World!");

    return 0;
}