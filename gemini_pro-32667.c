//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A node in a linked list to represent a subscriber
typedef struct subscriber {
  char name[50];
  char email[50];
  struct subscriber *next;
} subscriber_t;

// The head of the linked list of subscribers
subscriber_t *head = NULL;

// Add a new subscriber to the list
void add_subscriber(char *name, char *email) {
  // Create a new subscriber node
  subscriber_t *new_subscriber = malloc(sizeof(subscriber_t));
  if (new_subscriber == NULL) {
    perror("Error allocating memory for new subscriber");
    exit(1);
  }

  // Copy the name and email into the new node
  strcpy(new_subscriber->name, name);
  strcpy(new_subscriber->email, email);

  // Add the new node to the front of the list
  new_subscriber->next = head;
  head = new_subscriber;
}

// Remove a subscriber from the list
void remove_subscriber(char *email) {
  // Find the subscriber to remove
  subscriber_t *current = head;
  subscriber_t *previous = NULL;
  while (current != NULL) {
    if (strcmp(current->email, email) == 0) {
      break;
    }
    previous = current;
    current = current->next;
  }

  // If the subscriber was not found, return
  if (current == NULL) {
    printf("Error: Subscriber with email %s not found\n", email);
    return;
  }

  // Remove the subscriber from the list
  if (previous == NULL) {
    // The subscriber is the head of the list
    head = current->next;
  } else {
    // The subscriber is in the middle or end of the list
    previous->next = current->next;
  }

  // Free the memory allocated to the subscriber
  free(current);
}

// Send a message to all subscribers
void send_message(char *subject, char *body) {
  // Iterate over the list of subscribers
  subscriber_t *current = head;
  while (current != NULL) {
    // Send the message to the subscriber
    printf("Sending message to %s (%s)\n", current->name, current->email);
    printf("Subject: %s\nBody: %s\n\n", subject, body);

    // Move to the next subscriber
    current = current->next;
  }
}

// Print the list of subscribers
void print_subscribers() {
  // Iterate over the list of subscribers
  subscriber_t *current = head;
  while (current != NULL) {
    // Print the subscriber's name and email
    printf("%s (%s)\n", current->name, current->email);

    // Move to the next subscriber
    current = current->next;
  }
}

// The main function
int main() {
  // Add some subscribers to the list
  add_subscriber("John Doe", "johndoe@example.com");
  add_subscriber("Jane Doe", "janedoe@example.com");
  add_subscriber("Bill Smith", "billsmith@example.com");

  // Print the list of subscribers
  printf("List of subscribers:\n");
  print_subscribers();

  // Send a message to all subscribers
  send_message("Hello, subscribers!", "This is a test message");

  // Remove a subscriber from the list
  remove_subscriber("billsmith@example.com");

  // Print the list of subscribers
  printf("List of subscribers:\n");
  print_subscribers();

  return 0;
}