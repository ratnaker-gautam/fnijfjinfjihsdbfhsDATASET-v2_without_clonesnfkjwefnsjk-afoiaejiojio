//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: mathematical
// C Mailing List Manager Example Program in Mathematical Style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define maximum number of subscribers and email length
#define MAX_SUBSCRIBERS 1000
#define MAX_EMAIL_LENGTH 100

// Subscriber structure definition
typedef struct {
    char email[MAX_EMAIL_LENGTH];
    int subscribed;
} Subscriber;

// Function prototypes
void addSubscriber(Subscriber* subscribers, int numSubscribers, char* email);
void removeSubscriber(Subscriber* subscribers, int numSubscribers, char* email);
void printSubscriberList(Subscriber* subscribers, int numSubscribers);
void sendEmail(Subscriber* subscribers, int numSubscribers, char* subject, char* body);

int main() {
    // Initialize subscriber list
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    // Add some subscribers
    addSubscriber(subscribers, numSubscribers, "john.doe@example.com");
    addSubscriber(subscribers, numSubscribers, "jane.doe@example.com");

    // Print subscriber list
    printf("Current subscriber list:\n");
    printSubscriberList(subscribers, numSubscribers);

    // Send an email to all subscribers
    sendEmail(subscribers, numSubscribers, "Hello World!", "This is a test email.");

    return 0;
}

// Function to add a subscriber to the list
void addSubscriber(Subscriber* subscribers, int numSubscribers, char* email) {
    // Check if there is space for a new subscriber
    if (numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Cannot add more subscribers.\n");
        return;
    }

    // Add the new subscriber
    strcpy(subscribers[numSubscribers].email, email);
    subscribers[numSubscribers].subscribed = 1;
    numSubscribers++;
}

// Function to remove a subscriber from the list
void removeSubscriber(Subscriber* subscribers, int numSubscribers, char* email) {
    // Search for the subscriber
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            // Remove the subscriber
            subscribers[i].subscribed = 0;
            numSubscribers--;
            break;
        }
    }
}

// Function to print the subscriber list
void printSubscriberList(Subscriber* subscribers, int numSubscribers) {
    printf("Subscriber List:\n");
    printf("-----------------\n");
    printf("Email\tSubscribed\n");
    printf("-----------------\n");

    int i;
    for (i = 0; i < numSubscribers; i++) {
        printf("%s\t%s\n", subscribers[i].email, subscribers[i].subscribed? "Yes" : "No");
    }
}

// Function to send an email to all subscribers
void sendEmail(Subscriber* subscribers, int numSubscribers, char* subject, char* body) {
    // Open email server connection
    FILE* emailServer = fopen("email_server", "w");
    if (emailServer == NULL) {
        printf("Error: Cannot connect to email server.\n");
        return;
    }

    // Send email to each subscriber
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (subscribers[i].subscribed) {
            // Compose email message
            char emailMessage[MAX_EMAIL_LENGTH];
            sprintf(emailMessage, "Subject: %s\n\n%s", subject, body);

            // Send email
            fputs(emailMessage, emailServer);
            fputs("\n", emailServer);
        }
    }

    // Close email server connection
    fclose(emailServer);
}