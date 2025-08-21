//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the maximum length of a subscriber's email address
#define MAX_EMAIL_LENGTH 255

// Define the maximum length of a subscriber's name
#define MAX_NAME_LENGTH 255

// Define the maximum length of a subject line
#define MAX_SUBJECT_LENGTH 255

// Define the maximum length of a message body
#define MAX_BODY_LENGTH 1024

// Structure to store subscriber information
typedef struct subscriber {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_NAME_LENGTH];
    int subscribed;
} subscriber;

// Structure to store a message
typedef struct message {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int sent;
} message;

// Array to store subscribers
subscriber subscribers[MAX_SUBSCRIBERS];

// Array to store messages
message messages[MAX_SUBSCRIBERS];

// Function to add a subscriber to the mailing list
void add_subscriber(char *email, char *name) {
    // Check if the subscriber is already on the list
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Subscriber %s is already on the list.\n", email);
            return;
        }
    }

    // Find the first available slot in the array
    int index = -1;
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (!subscribers[i].subscribed) {
            index = i;
            break;
        }
    }

    // If there are no available slots, print an error message
    if (index == -1) {
        printf("The mailing list is full.\n");
        return;
    }

    // Add the subscriber to the array
    strcpy(subscribers[index].email, email);
    strcpy(subscribers[index].name, name);
    subscribers[index].subscribed = 1;

    // Print a success message
    printf("Subscriber %s added to the list.\n", email);
}

// Function to remove a subscriber from the mailing list
void remove_subscriber(char *email) {
    // Find the subscriber in the array
    int index = -1;
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            index = i;
            break;
        }
    }

    // If the subscriber is not on the list, print an error message
    if (index == -1) {
        printf("Subscriber %s not found.\n", email);
        return;
    }

    // Remove the subscriber from the array
    subscribers[index].subscribed = 0;

    // Print a success message
    printf("Subscriber %s removed from the list.\n", email);
}

// Function to send a message to all subscribers
void send_message(char *subject, char *body) {
    // Create a new message
    message message;
    strcpy(message.subject, subject);
    strcpy(message.body, body);
    message.sent = 0;

    // Add the message to the array
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (subscribers[i].subscribed) {
            messages[i] = message;
        }
    }

    // Print a success message
    printf("Message sent to all subscribers.\n");
}

// Function to print the list of subscribers
void print_subscribers() {
    printf("Subscribers:\n");
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (subscribers[i].subscribed) {
            printf("%s (%s)\n", subscribers[i].name, subscribers[i].email);
        }
    }
}

// Function to print the list of messages
void print_messages() {
    printf("Messages:\n");
    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (messages[i].sent) {
            printf("%s\n%s\n", messages[i].subject, messages[i].body);
        }
    }
}

// Main function
int main() {
    // Add some sample subscribers to the list
    add_subscriber("john@example.com", "John Doe");
    add_subscriber("jane@example.com", "Jane Doe");
    add_subscriber("bob@example.com", "Bob Smith");

    // Send a message to all subscribers
    send_message("Hello, world!", "This is a test message.");

    // Print the list of subscribers
    print_subscribers();

    // Print the list of messages
    print_messages();

    return 0;
}