//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the structure of a subscriber
typedef struct subscriber {
    char name[50];
    char email[50];
    int subscribed;
} subscriber;

// Create an array of subscribers
subscriber subscribers[MAX_SUBSCRIBERS];

// Initialize the number of subscribers
int num_subscribers = 0;

// Function to add a subscriber to the mailing list
void add_subscriber(char *name, char *email) {
    // Check if the subscriber already exists
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Subscriber %s already exists.\n", name);
            return;
        }
    }

    // Add the subscriber to the array
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;

    // Print a message to the user
    printf("Subscriber %s added to the mailing list.\n", name);
}

// Function to remove a subscriber from the mailing list
void remove_subscriber(char *email) {
    // Find the subscriber in the array
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            // Remove the subscriber from the array
            for (int j = i; j < num_subscribers - 1; j++) {
                subscribers[j] = subscribers[j + 1];
            }
            num_subscribers--;

            // Print a message to the user
            printf("Subscriber %s removed from the mailing list.\n", subscribers[i].name);
            return;
        }
    }

    // Print a message to the user
    printf("Subscriber %s not found.\n", email);
}

// Function to send an email to all subscribers
void send_email(char *subject, char *body) {
    // Loop through the array of subscribers
    for (int i = 0; i < num_subscribers; i++) {
        // Check if the subscriber is subscribed
        if (subscribers[i].subscribed) {
            // Send the email to the subscriber
            printf("Sending email to %s <%s>:\n", subscribers[i].name, subscribers[i].email);
            printf("Subject: %s\n", subject);
            printf("Body: %s\n", body);
        }
    }
}

// Function to print the list of subscribers
void print_subscribers() {
    // Loop through the array of subscribers
    for (int i = 0; i < num_subscribers; i++) {
        // Print the subscriber's name and email address
        printf("%s <%s>\n", subscribers[i].name, subscribers[i].email);
    }
}

// Main function
int main() {
    // Add some example subscribers to the mailing list
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");
    add_subscriber("Bob Smith", "bob.smith@example.com");

    // Send an email to all subscribers
    send_email("Welcome to the Mailing List!", "This is a welcome email to the mailing list.");

    // Print the list of subscribers
    printf("List of subscribers:\n");
    print_subscribers();

    // Remove a subscriber from the mailing list
    remove_subscriber("bob.smith@example.com");

    // Print the list of subscribers
    printf("List of subscribers after removing Bob Smith:\n");
    print_subscribers();

    return 0;
}