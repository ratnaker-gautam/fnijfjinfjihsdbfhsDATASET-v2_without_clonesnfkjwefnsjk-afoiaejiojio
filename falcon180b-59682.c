//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 1000

// Define the structure of a subscriber
typedef struct {
    char name[50];
    char email[100];
} subscriber;

// Initialize the subscribers array
subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

// Function to add a subscriber
void add_subscriber(char* name, char* email) {
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

// Function to remove a subscriber by email
void remove_subscriber(char* email) {
    int i;
    for(i=0; i<num_subscribers; i++) {
        if(strcmp(subscribers[i].email, email) == 0) {
            num_subscribers--;
            subscribers[i] = subscribers[num_subscribers];
        }
    }
}

// Function to send an email to all subscribers
void send_email(char* subject, char* body) {
    int i;
    for(i=0; i<num_subscribers; i++) {
        printf("Sending email to %s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

// Function to print the list of subscribers
void print_subscribers() {
    int i;
    for(i=0; i<num_subscribers; i++) {
        printf("%d. %s (%s)\n", i+1, subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    // Add some subscribers
    add_subscriber("John Doe", "john@example.com");
    add_subscriber("Jane Doe", "jane@example.com");

    // Print the list of subscribers
    printf("Current subscribers:\n");
    print_subscribers();

    // Send an email to all subscribers
    send_email("Test Email", "Hello, this is a test email!");

    // Remove a subscriber
    remove_subscriber("john@example.com");

    // Print the updated list of subscribers
    printf("\nUpdated list of subscribers:\n");
    print_subscribers();

    return 0;
}