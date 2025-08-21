//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the structure of a subscriber
typedef struct {
    char name[50];
    char email[100];
} Subscriber;

// Function to add a new subscriber
void addSubscriber(Subscriber* subscribers, int numSubscribers, char* name, char* email) {
    if (numSubscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    // Copy the name and email to the new subscriber
    strcpy(subscribers[numSubscribers].name, name);
    strcpy(subscribers[numSubscribers].email, email);

    // Increment the number of subscribers
    numSubscribers++;
}

// Function to send an email to all subscribers
void sendEmail(Subscriber* subscribers, int numSubscribers, char* subject, char* message) {
    for (int i = 0; i < numSubscribers; i++) {
        printf("Sending email to %s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

// Main function
int main() {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int numSubscribers = 0;

    // Add some subscribers
    addSubscriber(subscribers, numSubscribers, "Alice", "alice@example.com");
    addSubscriber(subscribers, numSubscribers, "Bob", "bob@example.com");
    addSubscriber(subscribers, numSubscribers, "Charlie", "charlie@example.com");

    // Send an email to all subscribers
    sendEmail(subscribers, numSubscribers, "Hello!", "This is a test email.");

    return 0;
}