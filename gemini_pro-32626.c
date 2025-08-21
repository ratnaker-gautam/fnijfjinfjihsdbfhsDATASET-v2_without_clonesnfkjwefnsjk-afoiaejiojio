//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the structure of a subscriber
typedef struct subscriber {
    char name[50];
    char email[50];
    bool subscribed;
} subscriber;

// Define the structure of the mailing list
typedef struct mailing_list {
    subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
} mailing_list;

// Function to add a subscriber to the mailing list
void add_subscriber(mailing_list *list, char *name, char *email) {
    // Check if the subscriber is already subscribed
    for (int i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0 && strcmp(list->subscribers[i].email, email) == 0) {
            printf("Subscriber already subscribed.\n");
            return;
        }
    }

    // Add the subscriber to the list
    strcpy(list->subscribers[list->num_subscribers].name, name);
    strcpy(list->subscribers[list->num_subscribers].email, email);
    list->subscribers[list->num_subscribers].subscribed = true;
    list->num_subscribers++;

    printf("Subscriber added.\n");
}

// Function to remove a subscriber from the mailing list
void remove_subscriber(mailing_list *list, char *name, char *email) {
    // Find the subscriber in the list
    int index = -1;
    for (int i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0 && strcmp(list->subscribers[i].email, email) == 0) {
            index = i;
            break;
        }
    }

    // If the subscriber was not found, print an error message
    if (index == -1) {
        printf("Subscriber not found.\n");
        return;
    }

    // Remove the subscriber from the list
    for (int i = index + 1; i < list->num_subscribers; i++) {
        list->subscribers[i - 1] = list->subscribers[i];
    }
    list->num_subscribers--;

    printf("Subscriber removed.\n");
}

// Function to send a message to all subscribers
void send_message(mailing_list *list, char *subject, char *body) {
    // Create a message header
    char header[256];
    sprintf(header, "From: Mailing List Manager <mailing-list@example.com>\n");
    sprintf(header, "%sTo: %s <%s>\n", header, list->subscribers[0].name, list->subscribers[0].email);
    sprintf(header, "%sSubject: %s\n", header, subject);
    sprintf(header, "%s\n", header);

    // Send the message to each subscriber
    for (int i = 0; i < list->num_subscribers; i++) {
        // Check if the subscriber is subscribed
        if (list->subscribers[i].subscribed) {
            // Send the message
            printf("Sending message to %s <%s>\n", list->subscribers[i].name, list->subscribers[i].email);
            printf("%s\n%s\n", header, body);
        }
    }
}

// Function to print the mailing list
void print_mailing_list(mailing_list *list) {
    printf("Mailing List:\n");
    for (int i = 0; i < list->num_subscribers; i++) {
        printf("%s <%s>\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

// Main function
int main() {
    // Create a mailing list
    mailing_list list;
    list.num_subscribers = 0;

    // Add some subscribers to the list
    add_subscriber(&list, "John Doe", "johndoe@example.com");
    add_subscriber(&list, "Jane Doe", "janedoe@example.com");
    add_subscriber(&list, "Bob Smith", "bobsmith@example.com");

    // Print the mailing list
    print_mailing_list(&list);

    // Send a message to the subscribers
    send_message(&list, "Hello", "This is a test message.");

    // Remove a subscriber from the list
    remove_subscriber(&list, "Bob Smith", "bobsmith@example.com");

    // Print the mailing list
    print_mailing_list(&list);

    return 0;
}