//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

void addSubscriber(Subscriber *subscribers, int numSubscribers, char *name, char *email) {
    if (numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Sorry, the list is full.\n");
        return;
    }

    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Subscriber already exists.\n");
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
            memmove(&subscribers[i], &subscribers[i + 1], sizeof(Subscriber) * (numSubscribers - i - 1));
            numSubscribers--;
            break;
        }
    }
}

void sendMessage(Subscriber *subscribers, int numSubscribers, char *message) {
    printf("Sending message to %d subscribers:\n", numSubscribers);
    int i;
    for (i = 0; i < numSubscribers; i++) {
        printf("  %s <%s>\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    addSubscriber(subscribers, numSubscribers, "John Doe", "john.doe@example.com");
    addSubscriber(subscribers, numSubscribers, "Jane Doe", "jane.doe@example.com");

    sendMessage(subscribers, numSubscribers, "Hello, world!");

    removeSubscriber(subscribers, numSubscribers, "john.doe@example.com");

    sendMessage(subscribers, numSubscribers, "Goodbye, John!");

    return 0;
}