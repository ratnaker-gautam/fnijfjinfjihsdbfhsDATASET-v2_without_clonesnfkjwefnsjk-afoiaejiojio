//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers and emails
#define MAX_SUBSCRIBERS 100
#define MAX_EMAILS 1000

// Define the subscriber struct
typedef struct subscriber {
    char name[50];
    char email[50];
} subscriber;

// Define the email struct
typedef struct email {
    char subject[50];
    char body[1000];
} email;

// Create the subscriber list
subscriber subscribers[MAX_SUBSCRIBERS];

// Create the email list
email emails[MAX_EMAILS];

// Initialize the number of subscribers and emails
int num_subscribers = 0;
int num_emails = 0;

// Function to add a subscriber to the list
void add_subscriber(char *name, char *email) {
    // Check if the subscriber list is full
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Subscriber list is full.\n");
        return;
    }

    // Add the subscriber to the list
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

// Function to remove a subscriber from the list
void remove_subscriber(char *email) {
    // Find the subscriber in the list
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            break;
        }
    }

    // Check if the subscriber was found
    if (i == num_subscribers) {
        printf("Error: Subscriber not found.\n");
        return;
    }

    // Remove the subscriber from the list
    for (; i < num_subscribers - 1; i++) {
        subscribers[i] = subscribers[i + 1];
    }
    num_subscribers--;
}

// Function to add an email to the list
void add_email(char *subject, char *body) {
    // Check if the email list is full
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Email list is full.\n");
        return;
    }

    // Add the email to the list
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    num_emails++;
}

// Function to send an email to all subscribers
void send_email(char *subject, char *body) {
    // Add the email to the list
    add_email(subject, body);

    // Send the email to all subscribers
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("To: %s <%s>\n", subscribers[i].name, subscribers[i].email);
        printf("Subject: %s\n", subject);
        printf("Body: %s\n\n", body);
    }
}

// Function to print the subscriber list
void print_subscribers() {
    // Print the subscriber list
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("%s <%s>\n", subscribers[i].name, subscribers[i].email);
    }
}

// Function to print the email list
void print_emails() {
    // Print the email list
    int i;
    for (i = 0; i < num_emails; i++) {
        printf("Subject: %s\n", emails[i].subject);
        printf("Body: %s\n\n", emails[i].body);
    }
}

// Main function
int main() {
    // Add some subscribers to the list
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");

    // Print the subscriber list
    printf("Subscribers:\n");
    print_subscribers();

    // Add some emails to the list
    add_email("Welcome to the mailing list", "This is a welcome email to the mailing list.");
    add_email("Important update", "This is an important update about the mailing list.");

    // Print the email list
    printf("\nEmails:\n");
    print_emails();

    // Send an email to all subscribers
    send_email("New email", "This is a new email.");

    return 0;
}