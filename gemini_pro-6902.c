//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the maximum length of an email address
#define MAX_EMAIL_LENGTH 100

// Define the maximum length of a message
#define MAX_MESSAGE_LENGTH 1000

// Structure to represent a subscriber
typedef struct subscriber {
    char email[MAX_EMAIL_LENGTH];
    int subscribed;
} subscriber_t;

// Structure to represent the mailing list
typedef struct mailing_list {
    subscriber_t subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
} mailing_list_t;

// Function to initialize the mailing list
void mailing_list_init(mailing_list_t *list) {
    list->num_subscribers = 0;
}

// Function to add a subscriber to the mailing list
void mailing_list_add_subscriber(mailing_list_t *list, char *email) {
    // Check if the email address is valid
    if (strlen(email) > MAX_EMAIL_LENGTH) {
        printf("Invalid email address: %s\n", email);
        return;
    }

    // Check if the subscriber is already on the list
    for (int i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            printf("Subscriber already on the list: %s\n", email);
            return;
        }
    }

    // Add the subscriber to the list
    strcpy(list->subscribers[list->num_subscribers].email, email);
    list->subscribers[list->num_subscribers].subscribed = 1;
    list->num_subscribers++;
}

// Function to remove a subscriber from the mailing list
void mailing_list_remove_subscriber(mailing_list_t *list, char *email) {
    // Check if the email address is valid
    if (strlen(email) > MAX_EMAIL_LENGTH) {
        printf("Invalid email address: %s\n", email);
        return;
    }

    // Find the subscriber on the list
    int index = -1;
    for (int i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].email, email) == 0) {
            index = i;
            break;
        }
    }

    // If the subscriber was not found, return
    if (index == -1) {
        printf("Subscriber not found: %s\n", email);
        return;
    }

    // Remove the subscriber from the list
    for (int i = index; i < list->num_subscribers - 1; i++) {
        list->subscribers[i] = list->subscribers[i + 1];
    }
    list->num_subscribers--;
}

// Function to send a message to all subscribers on the mailing list
void mailing_list_send_message(mailing_list_t *list, char *message) {
    // Check if the message is valid
    if (strlen(message) > MAX_MESSAGE_LENGTH) {
        printf("Invalid message: %s\n", message);
        return;
    }

    // Send the message to all subscribers
    for (int i = 0; i < list->num_subscribers; i++) {
        if (list->subscribers[i].subscribed) {
            printf("Sending message to: %s\n", list->subscribers[i].email);
            printf("Message: %s\n", message);
        }
    }
}

// Function to print the mailing list
void mailing_list_print(mailing_list_t *list) {
    printf("Mailing list:\n");
    for (int i = 0; i < list->num_subscribers; i++) {
        printf("%s\n", list->subscribers[i].email);
    }
}

int main() {
    // Initialize the mailing list
    mailing_list_t mailing_list;
    mailing_list_init(&mailing_list);

    // Add some subscribers to the mailing list
    mailing_list_add_subscriber(&mailing_list, "user1@example.com");
    mailing_list_add_subscriber(&mailing_list, "user2@example.com");
    mailing_list_add_subscriber(&mailing_list, "user3@example.com");

    // Print the mailing list
    mailing_list_print(&mailing_list);

    // Send a message to all subscribers on the mailing list
    mailing_list_send_message(&mailing_list, "Hello world!");

    // Remove a subscriber from the mailing list
    mailing_list_remove_subscriber(&mailing_list, "user2@example.com");

    // Print the mailing list
    mailing_list_print(&mailing_list);

    return 0;
}