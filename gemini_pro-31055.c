//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// The maximum size of a message
#define MAX_MESSAGE_SIZE 1024

// The structure of a subscriber
typedef struct subscriber {
    char name[100];
    char email[100];
} subscriber;

// The structure of a message
typedef struct message {
    char sender[100];
    char subject[100];
    char body[MAX_MESSAGE_SIZE];
} message;

// The global array of subscribers
subscriber subscribers[MAX_SUBSCRIBERS];

// The global array of messages
message messages[MAX_SUBSCRIBERS];

// The number of subscribers
int num_subscribers = 0;

// The number of messages
int num_messages = 0;

// The main function
int main() {
    // Add some sample subscribers
    strcpy(subscribers[0].name, "John Doe");
    strcpy(subscribers[0].email, "john.doe@example.com");
    num_subscribers++;

    strcpy(subscribers[1].name, "Jane Smith");
    strcpy(subscribers[1].email, "jane.smith@example.com");
    num_subscribers++;

    // Add some sample messages
    strcpy(messages[0].sender, "John Doe");
    strcpy(messages[0].subject, "Hello, world!");
    strcpy(messages[0].body, "This is a test message.");
    num_messages++;

    strcpy(messages[1].sender, "Jane Smith");
    strcpy(messages[1].subject, "Re: Hello, world!");
    strcpy(messages[1].body, "This is a response to John's message.");
    num_messages++;

    // Print the list of subscribers
    printf("Subscribers:\n");
    for (int i = 0; i < num_subscribers; i++) {
        printf("%s (%s)\n", subscribers[i].name, subscribers[i].email);
    }

    // Print the list of messages
    printf("\nMessages:\n");
    for (int i = 0; i < num_messages; i++) {
        printf("%s (%s):\n%s\n", messages[i].sender, messages[i].subject, messages[i].body);
    }

    return 0;
}