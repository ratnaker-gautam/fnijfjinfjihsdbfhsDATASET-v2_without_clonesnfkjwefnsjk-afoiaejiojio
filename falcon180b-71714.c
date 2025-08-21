//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100
#define SUBJECT_MAX_LENGTH 200
#define BODY_MAX_LENGTH 1000

// Struct to hold subscriber data
typedef struct {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

// Function to add a subscriber
void addSubscriber(Subscriber* subscribers, int numSubscribers, char* name, char* email) {
    if (numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strcpy(subscribers[numSubscribers].name, name);
    strcpy(subscribers[numSubscribers].email, email);
    numSubscribers++;
}

// Function to send email to all subscribers
void sendEmail(Subscriber* subscribers, int numSubscribers, char* subject, char* body) {
    printf("Sending email to %d subscribers...\n", numSubscribers);
    for (int i = 0; i < numSubscribers; i++) {
        printf("Sending email to %s (%s)...\n", subscribers[i].name, subscribers[i].email);
    }
}

// Function to remove a subscriber
void removeSubscriber(Subscriber* subscribers, int numSubscribers, char* email) {
    for (int i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Removing subscriber: %s (%s)\n", subscribers[i].name, subscribers[i].email);
            for (int j = i; j < numSubscribers - 1; j++) {
                subscribers[j] = subscribers[j + 1];
            }
            numSubscribers--;
            break;
        }
    }
}

// Function to list all subscribers
void listSubscribers(Subscriber* subscribers, int numSubscribers) {
    printf("List of subscribers:\n");
    for (int i = 0; i < numSubscribers; i++) {
        printf("%s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    // Add some subscribers
    addSubscriber(subscribers, numSubscribers, "John Doe", "john.doe@example.com");
    addSubscriber(subscribers, numSubscribers, "Jane Smith", "jane.smith@example.com");

    // List subscribers
    listSubscribers(subscribers, numSubscribers);

    // Remove a subscriber
    removeSubscriber(subscribers, numSubscribers, "john.doe@example.com");

    // List subscribers again
    listSubscribers(subscribers, numSubscribers);

    // Send email to all subscribers
    char subject[SUBJECT_MAX_LENGTH] = "Hello, World!";
    char body[BODY_MAX_LENGTH] = "This is a test email sent using the Mailing List Manager.";
    sendEmail(subscribers, numSubscribers, subject, body);

    return 0;
}