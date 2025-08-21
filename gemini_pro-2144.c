//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the maximum length of a subscriber's email address
#define MAX_EMAIL_LENGTH 50

// Define the maximum length of a message
#define MAX_MESSAGE_LENGTH 1000

// Define the types of messages that can be sent
enum message_type {
  MESSAGE_TYPE_PLAINTEXT,
  MESSAGE_TYPE_HTML
};

// Define the structure of a subscriber
typedef struct subscriber {
  char email_address[MAX_EMAIL_LENGTH];
  enum message_type preferred_message_type;
} subscriber;

// Define the structure of a message
typedef struct message {
  char sender[MAX_EMAIL_LENGTH];
  char subject[MAX_MESSAGE_LENGTH];
  char body[MAX_MESSAGE_LENGTH];
  enum message_type type;
} message;

// Define the structure of the mailing list
typedef struct mailing_list {
  subscriber subscribers[MAX_SUBSCRIBERS];
  int num_subscribers;
  message messages[MAX_MESSAGE_LENGTH];
  int num_messages;
} mailing_list;

// Create a new mailing list
mailing_list *create_mailing_list() {
  mailing_list *list = malloc(sizeof(mailing_list));
  list->num_subscribers = 0;
  list->num_messages = 0;
  return list;
}

// Add a new subscriber to the mailing list
void add_subscriber(mailing_list *list, subscriber *subscriber) {
  if (list->num_subscribers < MAX_SUBSCRIBERS) {
    list->subscribers[list->num_subscribers] = *subscriber;
    list->num_subscribers++;
  }
}

// Send a message to all subscribers
void send_message(mailing_list *list, message *message) {
  for (int i = 0; i < list->num_subscribers; i++) {
    // Send the message to the subscriber
    // ...
  }
}

// Delete a message from the mailing list
void delete_message(mailing_list *list, int message_index) {
  if (message_index < 0 || message_index >= list->num_messages) {
    return;
  }

  // Delete the message
  // ...

  // Shift the remaining messages down
  for (int i = message_index + 1; i < list->num_messages; i++) {
    list->messages[i - 1] = list->messages[i];
  }

  // Decrement the number of messages
  list->num_messages--;
}

// Print the subscribers
void print_subscribers(mailing_list *list) {
  for (int i = 0; i < list->num_subscribers; i++) {
    printf("Subscriber %d:\n", i + 1);
    printf("  Email address: %s\n", list->subscribers[i].email_address);
    printf("  Preferred message type: %s\n", list->subscribers[i].preferred_message_type);
  }
}

// Print the messages
void print_messages(mailing_list *list) {
  for (int i = 0; i < list->num_messages; i++) {
    printf("Message %d:\n", i + 1);
    printf("  Sender: %s\n", list->messages[i].sender);
    printf("  Subject: %s\n", list->messages[i].subject);
    printf("  Body: %s\n", list->messages[i].body);
    printf("  Type: %s\n", list->messages[i].type);
  }
}

// Free the memory allocated for the mailing list
void free_mailing_list(mailing_list *list) {
  free(list);
}

// Main function
int main() {
  // Create a new mailing list
  mailing_list *list = create_mailing_list();

  // Add some subscribers to the mailing list
  subscriber subscriber1 = {"bob@example.com", MESSAGE_TYPE_PLAINTEXT};
  add_subscriber(list, &subscriber1);

  subscriber subscriber2 = {"alice@example.com", MESSAGE_TYPE_HTML};
  add_subscriber(list, &subscriber2);

  // Send a message to the mailing list
  message message = {"john@example.com", "Hello, world!", "This is a test message.", MESSAGE_TYPE_PLAINTEXT};
  send_message(list, &message);

  // Delete a message from the mailing list
  delete_message(list, 0);

  // Print the subscribers
  print_subscribers(list);

  // Print the messages
  print_messages(list);

  // Free the memory allocated for the mailing list
  free_mailing_list(list);

  return 0;
}