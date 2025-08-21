//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the maximum size of a message
#define MAX_MESSAGE_SIZE 1024

// Define the structure of a subscriber
typedef struct subscriber {
    char email[256];
    int subscribed;
} subscriber_t;

// Define the structure of a message
typedef struct message {
    char message[MAX_MESSAGE_SIZE];
    int sent;
} message_t;

// Define the structure of the mailing list manager
typedef struct mailing_list_manager {
    subscriber_t subscribers[MAX_SUBSCRIBERS];
    message_t messages[MAX_SUBSCRIBERS];
    int num_subscribers;
    int num_messages;
} mailing_list_manager_t;

// Create a new mailing list manager
mailing_list_manager_t *create_mailing_list_manager() {
    mailing_list_manager_t *m = malloc(sizeof(mailing_list_manager_t));
    m->num_subscribers = 0;
    m->num_messages = 0;
    return m;
}

// Add a new subscriber to the mailing list
void add_subscriber(mailing_list_manager_t *m, char *email) {
    m->subscribers[m->num_subscribers].subscribed = 1;
    strcpy(m->subscribers[m->num_subscribers].email, email);
    m->num_subscribers++;
}

// Remove a subscriber from the mailing list
void remove_subscriber(mailing_list_manager_t *m, char *email) {
    for (int i = 0; i < m->num_subscribers; i++) {
        if (strcmp(m->subscribers[i].email, email) == 0) {
            m->subscribers[i].subscribed = 0;
            break;
        }
    }
}

// Send a message to all subscribers
void send_message(mailing_list_manager_t *m, char *message) {
    for (int i = 0; i < m->num_subscribers; i++) {
        if (m->subscribers[i].subscribed) {
            strcpy(m->messages[m->num_messages].message, message);
            m->messages[m->num_messages].sent = 1;
            m->num_messages++;
        }
    }
}

// Get the number of subscribers
int get_num_subscribers(mailing_list_manager_t *m) {
    return m->num_subscribers;
}

// Get the number of messages sent
int get_num_messages(mailing_list_manager_t *m) {
    return m->num_messages;
}

// Get the email address of a subscriber
char *get_subscriber_email(mailing_list_manager_t *m, int index) {
    return m->subscribers[index].email;
}

// Check if a subscriber is subscribed
int is_subscriber_subscribed(mailing_list_manager_t *m, int index) {
    return m->subscribers[index].subscribed;
}

// Get the message of a message
char *get_message_message(mailing_list_manager_t *m, int index) {
    return m->messages[index].message;
}

// Check if a message has been sent
int is_message_sent(mailing_list_manager_t *m, int index) {
    return m->messages[index].sent;
}

// Main function
int main() {
    // Create a new mailing list manager
    mailing_list_manager_t *m = create_mailing_list_manager();

    // Add some subscribers to the mailing list
    add_subscriber(m, "john@example.com");
    add_subscriber(m, "jane@example.com");
    add_subscriber(m, "bob@example.com");

    // Send a message to all subscribers
    send_message(m, "Hello, world!");

    // Get the number of subscribers and messages
    int num_subscribers = get_num_subscribers(m);
    int num_messages = get_num_messages(m);

    // Print the subscribers and messages
    printf("Number of subscribers: %d\n", num_subscribers);
    for (int i = 0; i < num_subscribers; i++) {
        printf("Subscriber %d: %s\n", i, get_subscriber_email(m, i));
    }

    printf("\nNumber of messages: %d\n", num_messages);
    for (int i = 0; i < num_messages; i++) {
        printf("Message %d: %s\n", i, get_message_message(m, i));
    }

    // Free the mailing list manager
    free(m);

    return 0;
}