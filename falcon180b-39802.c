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

int numSubscribers = 0;
Subscriber subscribers[MAX_SUBSCRIBERS];

void addSubscriber(char* name, char* email) {
    if (numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Error: Subscriber with email %s already exists.\n", email);
            return;
        }
    }

    strcpy(subscribers[numSubscribers].name, name);
    strcpy(subscribers[numSubscribers].email, email);
    numSubscribers++;

    printf("Subscriber %s with email %s added successfully.\n", name, email);
}

void removeSubscriber(char* email) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            strcpy(subscribers[i].name, "");
            strcpy(subscribers[i].email, "");
            numSubscribers--;

            printf("Subscriber with email %s removed successfully.\n", email);
            return;
        }
    }

    printf("Error: Subscriber with email %s not found.\n", email);
}

void sendEmail(char* subject, char* message, char* senderEmail) {
    printf("Sending email to all subscribers...\n");
    printf("Subject: %s\n", subject);
    printf("Message:\n%s\n", message);
    printf("Sender Email: %s\n", senderEmail);
}

void printSubscribers() {
    printf("Subscribers:\n");
    printf("--------------------\n");
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (subscribers[i].name[0]!= '\0') {
            printf("%s (%s)\n", subscribers[i].name, subscribers[i].email);
        }
    }
}

int main() {
    addSubscriber("John Doe", "john.doe@example.com");
    addSubscriber("Jane Doe", "jane.doe@example.com");
    printSubscribers();

    sendEmail("Test Email", "Hello, world!", "sender@example.com");

    removeSubscriber("john.doe@example.com");
    printSubscribers();

    return 0;
}