//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Subscriber data
typedef struct {
    char name[50];
    char email[50];
    int subscribed;
} Subscriber;

// Array of subscribers
Subscriber subscribers[MAX_SUBSCRIBERS];

// Number of subscribers
int num_subscribers = 0;

// Function to add a subscriber
void add_subscriber(char *name, char *email) {
    // Check if the subscriber already exists
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Subscriber '%s' already exists!\n", name);
            return;
        }
    }

    // Add the subscriber to the array
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;

    // Print a happy message
    printf("Subscriber '%s' added successfully!\n", name);
}

// Function to remove a subscriber
void remove_subscriber(char *email) {
    // Check if the subscriber exists
    int found = 0;
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            found = 1;
            subscribers[i].subscribed = 0;
            break;
        }
    }

    // Print a happy message
    if (found) {
        printf("Subscriber '%s' removed successfully!\n", email);
    } else {
        printf("Subscriber '%s' not found!\n", email);
    }
}

// Function to send an email to all subscribers
void send_email(char *subject, char *body) {
    // Loop through all subscribers
    for (int i = 0; i < num_subscribers; i++) {
        // If the subscriber is subscribed, send them an email
        if (subscribers[i].subscribed) {
            printf("Sending email to '%s' (%s):\n", subscribers[i].name, subscribers[i].email);
            printf("Subject: %s\n", subject);
            printf("Body: %s\n", body);
        }
    }

    // Print a happy message
    printf("Emails sent successfully!\n");
}

// Main function
int main() {
    // Add some sample subscribers
    add_subscriber("John Doe", "johndoe@example.com");
    add_subscriber("Jane Doe", "janedoe@example.com");
    add_subscriber("Happy Bunny", "happybunny@example.com");

    // Send an email to all subscribers
    send_email("Welcome to the Happy Newsletter!", "This is your first newsletter. We hope you enjoy it!");

    // Remove a subscriber
    remove_subscriber("janedoe@example.com");

    // Send another email to all subscribers
    send_email("Happy Easter!", "We wish you a happy and hoppy Easter!");

    return 0;
}