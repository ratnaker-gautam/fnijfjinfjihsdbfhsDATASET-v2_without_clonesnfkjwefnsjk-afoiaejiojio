//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the maximum length of a subscriber's email address
#define MAX_EMAIL_LENGTH 50

// Define the maximum length of a subscriber's name
#define MAX_NAME_LENGTH 50

// Define the structure of a subscriber
typedef struct subscriber {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_NAME_LENGTH];
} subscriber;

// Create an array of subscribers
subscriber subscribers[MAX_SUBSCRIBERS];

// Initialize the number of subscribers to 0
int num_subscribers = 0;

// Function to add a new subscriber to the list
void add_subscriber(char *email, char *name) {
    // Check if the list is full
    if (num_subscribers == MAX_SUBSCRIBERS) {
        printf("Sorry, the mailing list is full!\n");
        return;
    }

    // Check if the email address is valid
    if (!strchr(email, '@')) {
        printf("Sorry, that's not a valid email address!\n");
        return;
    }

    // Copy the email address and name to the subscriber struct
    strcpy(subscribers[num_subscribers].email, email);
    strcpy(subscribers[num_subscribers].name, name);

    // Increment the number of subscribers
    num_subscribers++;
}

// Function to remove a subscriber from the list
void remove_subscriber(char *email) {
    // Find the subscriber by email address
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            break;
        }
    }

    // Check if the subscriber was found
    if (i == num_subscribers) {
        printf("Sorry, that subscriber is not on the list!\n");
        return;
    }

    // Shift all the subscribers after the one being removed down one spot
    for (i; i < num_subscribers - 1; i++) {
        subscribers[i] = subscribers[i + 1];
    }

    // Decrement the number of subscribers
    num_subscribers--;
}

// Function to print the list of subscribers
void print_subscribers() {
    // Print the header
    printf("Mailing List Subscribers:\n");

    // Print each subscriber's email address and name
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("%s (%s)\n", subscribers[i].email, subscribers[i].name);
    }
}

// Function to send a message to all subscribers
void send_message(char *subject, char *body) {
    // Send the message to each subscriber
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("Sending message to %s (%s):\n", subscribers[i].email, subscribers[i].name);
        printf("Subject: %s\n", subject);
        printf("Body: %s\n", body);
    }
}

// Main function
int main() {
    // Add some sample subscribers to the list
    add_subscriber("john@example.com", "John Doe");
    add_subscriber("jane@example.com", "Jane Doe");
    add_subscriber("bob@example.com", "Bob Smith");

    // Print the list of subscribers
    print_subscribers();

    // Send a message to all subscribers
    send_message("Hello from the mailing list!", "This is a test message. Please ignore.");

    // Remove a subscriber from the list
    remove_subscriber("bob@example.com");

    // Print the list of subscribers again
    print_subscribers();

    return 0;
}