//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a subscriber's details
typedef struct subscriber {
    char name[50];
    char email[50];
} subscriber_t;

// Linked list node to store a subscriber's details
typedef struct node {
    subscriber_t subscriber;
    struct node *next;
} node_t;

// Head of the linked list
node_t *head = NULL;

// Function to add a subscriber to the mailing list
void add_subscriber(char *name, char *email) {
    // Allocate memory for the new node
    node_t *new_node = (node_t *)malloc(sizeof(node_t));

    // Check if memory allocation was successful
    if (new_node == NULL) {
        printf("Error: Could not allocate memory for new node.\n");
        return;
    }

    // Copy the subscriber's details to the new node
    strcpy(new_node->subscriber.name, name);
    strcpy(new_node->subscriber.email, email);

    // Add the new node to the beginning of the linked list
    new_node->next = head;
    head = new_node;
}

// Function to remove a subscriber from the mailing list
void remove_subscriber(char *email) {
    // Pointer to the previous node
    node_t *prev = NULL;

    // Pointer to the current node
    node_t *current = head;

    // Traverse the linked list until the subscriber is found
    while (current != NULL && strcmp(current->subscriber.email, email) != 0) {
        prev = current;
        current = current->next;
    }

    // Check if the subscriber was found
    if (current == NULL) {
        printf("Error: Subscriber not found.\n");
        return;
    }

    // Remove the subscriber from the linked list
    if (prev == NULL) {
        head = current->next;
    } else {
        prev->next = current->next;
    }

    // Free the memory allocated for the subscriber
    free(current);
}

// Function to print the mailing list
void print_mailing_list() {
    // Pointer to the current node
    node_t *current = head;

    // Traverse the linked list and print the subscriber's details
    while (current != NULL) {
        printf("%s (%s)\n", current->subscriber.name, current->subscriber.email);
        current = current->next;
    }
}

// Function to send an email to all subscribers
void send_email(char *subject, char *body) {
    // Pointer to the current node
    node_t *current = head;

    // Traverse the linked list and send an email to each subscriber
    while (current != NULL) {
        // TODO: Implement email sending functionality
        printf("Sending email to %s (%s)...\n", current->subscriber.name, current->subscriber.email);
        current = current->next;
    }
}

// Main function
int main() {
    // Add some subscribers to the mailing list
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");
    add_subscriber("Bob Smith", "bob.smith@example.com");

    // Print the mailing list
    printf("Mailing list:\n");
    print_mailing_list();

    // Send an email to all subscribers
    send_email("Welcome to the mailing list!", "This is a test email.");

    // Remove a subscriber from the mailing list
    remove_subscriber("bob.smith@example.com");

    // Print the mailing list again
    printf("\nMailing list after removing Bob Smith:\n");
    print_mailing_list();

    return 0;
}