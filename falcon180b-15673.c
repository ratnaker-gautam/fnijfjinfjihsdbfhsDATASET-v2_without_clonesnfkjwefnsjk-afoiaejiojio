//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

// Struct to hold a subscriber's information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

// Function to add a new subscriber to the mailing list
void addSubscriber(Subscriber* subscribers, int numSubscribers, char* name, char* email) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            // Subscriber already exists, just update their name
            strcpy(subscribers[i].name, name);
            return;
        }
    }
    // Add new subscriber
    strcpy(subscribers[numSubscribers].name, name);
    strcpy(subscribers[numSubscribers].email, email);
    numSubscribers++;
}

// Function to remove a subscriber from the mailing list
void removeSubscriber(Subscriber* subscribers, int numSubscribers, char* email) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            // Remove subscriber
            memmove(&subscribers[i], &subscribers[i+1], (numSubscribers - i - 1) * sizeof(Subscriber));
            numSubscribers--;
            return;
        }
    }
}

// Function to print the mailing list
void printMailingList(Subscriber* subscribers, int numSubscribers) {
    int i;
    for (i = 0; i < numSubscribers; i++) {
        printf("Name: %s, Email: %s\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    Subscriber subscribers[100]; // Initialize with enough space for 100 subscribers
    int numSubscribers = 0;

    // Add some subscribers
    addSubscriber(subscribers, numSubscribers, "John Doe", "johndoe@example.com");
    addSubscriber(subscribers, numSubscribers, "Jane Smith", "janesmith@example.com");

    // Print the mailing list
    printMailingList(subscribers, numSubscribers);

    // Remove a subscriber
    removeSubscriber(subscribers, numSubscribers, "johndoe@example.com");

    // Print the updated mailing list
    printMailingList(subscribers, numSubscribers);

    return 0;
}