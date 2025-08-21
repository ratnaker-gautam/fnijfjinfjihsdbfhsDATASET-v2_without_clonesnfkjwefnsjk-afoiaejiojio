//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Structure to store a subscriber
typedef struct {
    char name[50];
    char email[50];
} subscriber;

// Array of subscribers
subscriber subscribers[MAX_SUBSCRIBERS];

// Number of subscribers
int num_subscribers = 0;

// Function to add a subscriber
void add_subscriber(char *name, char *email) {
    // Check if the array is full
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: The mailing list is full.\n");
        return;
    }

    // Copy the name and email into the array
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);

    // Increment the number of subscribers
    num_subscribers++;
}

// Function to remove a subscriber
void remove_subscriber(char *email) {
    // Find the subscriber by email
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            break;
        }
    }

    // Check if the subscriber was found
    if (i == num_subscribers) {
        printf("Error: The subscriber was not found.\n");
        return;
    }

    // Shift the subscribers after the deleted subscriber
    for (i++; i < num_subscribers; i++) {
        strcpy(subscribers[i - 1].name, subscribers[i].name);
        strcpy(subscribers[i - 1].email, subscribers[i].email);
    }

    // Decrement the number of subscribers
    num_subscribers--;
}

// Function to print the subscribers
void print_subscribers() {
    // Iterate over the subscribers and print their names and emails
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("%s: %s\n", subscribers[i].name, subscribers[i].email);
    }
}

// Main function
int main() {
    // Add some subscribers
    add_subscriber("Mad Max", "mad.max@apocalypse.com");
    add_subscriber("Imperator Furiosa", "imperator.furiosa@apocalypse.com");
    add_subscriber("Nux", "nux@apocalypse.com");

    // Print the subscribers
    print_subscribers();

    // Remove a subscriber
    remove_subscriber("mad.max@apocalypse.com");

    // Print the subscribers
    print_subscribers();

    return 0;
}