//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: statistical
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
    int subscribed;
} subscriber;

// Define the email struct
typedef struct email {
    char subject[100];
    char body[1000];
    int sent;
} email;

// Create an array of subscribers
subscriber subscribers[MAX_SUBSCRIBERS];

// Create an array of emails
email emails[MAX_EMAILS];

// Initialize the number of subscribers and emails
int num_subscribers = 0;
int num_emails = 0;

// Function to add a subscriber
void add_subscriber(char *name, char *email) {
    // Check if the subscriber already exists
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Subscriber already exists\n");
            return;
        }
    }

    // Add the subscriber to the array
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].subscribed = 1;
    num_subscribers++;
}

// Function to remove a subscriber
void remove_subscriber(char *email) {
    // Find the subscriber in the array
    int index = -1;
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            index = i;
            break;
        }
    }

    // If the subscriber was not found, print an error message
    if (index == -1) {
        printf("Subscriber not found\n");
        return;
    }

    // Remove the subscriber from the array
    for (int i = index; i < num_subscribers - 1; i++) {
        subscribers[i] = subscribers[i + 1];
    }

    num_subscribers--;
}

// Function to send an email
void send_email(char *subject, char *body) {
    // Create a new email
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    emails[num_emails].sent = 0;
    num_emails++;

    // Send the email to all subscribed subscribers
    for (int i = 0; i < num_subscribers; i++) {
        if (subscribers[i].subscribed) {
            printf("Sending email to %s (%s)\n", subscribers[i].name, subscribers[i].email);
            emails[num_emails - 1].sent++;
        }
    }
}

// Function to print the statistics of the mailing list
void print_statistics() {
    // Print the number of subscribers
    printf("Number of subscribers: %d\n", num_subscribers);

    // Print the number of emails sent
    printf("Number of emails sent: %d\n", num_emails);

    // Print the average number of emails sent per subscriber
    printf("Average number of emails sent per subscriber: %.2f\n", (double)num_emails / num_subscribers);

    // Print the most popular email subject
    int max_sent = 0;
    char most_popular_subject[100];
    for (int i = 0; i < num_emails; i++) {
        if (emails[i].sent > max_sent) {
            max_sent = emails[i].sent;
            strcpy(most_popular_subject, emails[i].subject);
        }
    }

    printf("Most popular email subject: %s\n", most_popular_subject);
}

// Main function
int main() {
    // Add some subscribers
    add_subscriber("John Doe", "johndoe@example.com");
    add_subscriber("Jane Doe", "janedoe@example.com");
    add_subscriber("Bob Smith", "bobsmith@example.com");

    // Send some emails
    send_email("Welcome to the mailing list", "This is your first email from the mailing list.");
    send_email("Important update", "This is an important update about the mailing list.");
    send_email("New features", "This email contains information about the new features of the mailing list.");

    // Print the statistics of the mailing list
    print_statistics();

    return 0;
}