//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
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

int main() {
    FILE *subscribersFile = fopen("subscribers.txt", "r");
    if (subscribersFile == NULL) {
        printf("Error opening subscribers file.\n");
        return 1;
    }

    int numSubscribers = 0;
    Subscriber *subscribers = NULL;

    while (fscanf(subscribersFile, "%s %s\n", subscribers[numSubscribers].name, subscribers[numSubscribers].email)!= EOF) {
        numSubscribers++;
        subscribers = realloc(subscribers, sizeof(Subscriber) * numSubscribers);
    }

    fclose(subscribersFile);

    char subject[MAX_SUBJECT_LENGTH] = "Test Message";
    char message[MAX_MESSAGE_LENGTH] = "Hello, World!";

    Message messageToSend = { subject, message };

    for (int i = 0; i < numSubscribers; i++) {
        printf("Sending message to %s (%s)...\n", subscribers[i].name, subscribers[i].email);
        sendEmail(subscribers[i].email, messageToSend.subject, messageToSend.message);
    }

    return 0;
}

void sendEmail(char *email, char *subject, char *message) {
    printf("Sending email to %s with subject '%s' and message:\n%s\n", email, subject, message);
}