//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_LIST_SIZE 100
#define MAX_EMAIL_LENGTH 50
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

// Types
typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_EMAIL_LENGTH];
} subscriber;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} email;

// Global variables
subscriber subscribers[MAX_LIST_SIZE];
int num_subscribers = 0;
email emails[MAX_LIST_SIZE];
int num_emails = 0;

// Function prototypes
void add_subscriber(char *email, char *name);
void remove_subscriber(char *email);
void send_email(char *subject, char *body);
void print_subscribers();
void print_emails();

// Main function
int main() {
    // Add some subscribers
    add_subscriber("john@example.com", "John Doe");
    add_subscriber("jane@example.com", "Jane Doe");

    // Send an email
    send_email("Test email", "This is a test email.");

    // Print the subscribers
    print_subscribers();

    // Print the emails
    print_emails();

    return 0;
}

// Adds a subscriber to the list
void add_subscriber(char *email, char *name) {
    if (num_subscribers >= MAX_LIST_SIZE) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].email, email);
    strcpy(subscribers[num_subscribers].name, name);
    num_subscribers++;
}

// Removes a subscriber from the list
void remove_subscriber(char *email) {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            break;
        }
    }

    if (i == num_subscribers) {
        printf("Error: Subscriber not found.\n");
        return;
    }

    for (; i < num_subscribers - 1; i++) {
        subscribers[i] = subscribers[i + 1];
    }

    num_subscribers--;
}

// Sends an email to all subscribers
void send_email(char *subject, char *body) {
    int i;

    if (num_emails >= MAX_LIST_SIZE) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }

    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    num_emails++;

    for (i = 0; i < num_subscribers; i++) {
        printf("Sending email to %s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

// Prints the subscribers to the console
void print_subscribers() {
    int i;

    printf("Subscribers:\n");
    for (i = 0; i < num_subscribers; i++) {
        printf("%s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

// Prints the emails to the console
void print_emails() {
    int i;

    printf("Emails:\n");
    for (i = 0; i < num_emails; i++) {
        printf("%s: %s\n", emails[i].subject, emails[i].body);
    }
}