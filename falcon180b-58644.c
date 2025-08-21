//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} Message;

void addSubscriber(Subscriber* subscribers, int numSubscribers, char* name, char* email) {
    for (int i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Subscriber with email %s already exists.\n", email);
            return;
        }
    }
    strcpy(subscribers[numSubscribers].name, name);
    strcpy(subscribers[numSubscribers].email, email);
    printf("Subscriber %s added with email %s.\n", name, email);
    numSubscribers++;
}

void sendMessage(Subscriber* subscribers, int numSubscribers, Message* message) {
    for (int i = 0; i < numSubscribers; i++) {
        printf("Sending message to %s (%s)...\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    Subscriber subscribers[100];
    int numSubscribers = 0;

    addSubscriber(subscribers, numSubscribers, "John", "john@example.com");
    addSubscriber(subscribers, numSubscribers, "Jane", "jane@example.com");

    Message message;
    strcpy(message.subject, "A Romantic Message");
    strcpy(message.message, "Roses are red, violets are blue, I'm so glad I found you.");

    sendMessage(subscribers, numSubscribers, &message);

    return 0;
}