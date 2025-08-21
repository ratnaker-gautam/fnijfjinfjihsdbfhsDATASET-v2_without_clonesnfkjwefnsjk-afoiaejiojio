//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the maximum length of a subscriber's email address
#define MAX_EMAIL_LENGTH 100

// Define the maximum length of a message
#define MAX_MESSAGE_LENGTH 1000

// Create a struct to represent a subscriber
typedef struct subscriber {
  char email_address[MAX_EMAIL_LENGTH];
  int subscribed;
} subscriber_t;

// Create a struct to represent a mailing list
typedef struct mailing_list {
  subscriber_t subscribers[MAX_SUBSCRIBERS];
  int num_subscribers;
  char message[MAX_MESSAGE_LENGTH];
} mailing_list_t;

// Create a new mailing list
mailing_list_t *create_mailing_list() {
  mailing_list_t *mailing_list = (mailing_list_t *)malloc(sizeof(mailing_list_t));
  if (mailing_list == NULL) {
    return NULL;
  }

  mailing_list->num_subscribers = 0;

  return mailing_list;
}

// Free a mailing list
void free_mailing_list(mailing_list_t *mailing_list) {
  if (mailing_list == NULL) {
    return;
  }

  free(mailing_list);
}

// Add a subscriber to a mailing list
int add_subscriber(mailing_list_t *mailing_list, char *email_address) {
  if (mailing_list == NULL || email_address == NULL) {
    return -1;
  }

  if (mailing_list->num_subscribers >= MAX_SUBSCRIBERS) {
    return -1;
  }

  strcpy(mailing_list->subscribers[mailing_list->num_subscribers].email_address, email_address);
  mailing_list->subscribers[mailing_list->num_subscribers].subscribed = 1;
  mailing_list->num_subscribers++;

  return 0;
}

// Remove a subscriber from a mailing list
int remove_subscriber(mailing_list_t *mailing_list, char *email_address) {
  if (mailing_list == NULL || email_address == NULL) {
    return -1;
  }

  for (int i = 0; i < mailing_list->num_subscribers; i++) {
    if (strcmp(mailing_list->subscribers[i].email_address, email_address) == 0) {
      mailing_list->subscribers[i].subscribed = 0;
      return 0;
    }
  }

  return -1;
}

// Send a message to all subscribers on a mailing list
int send_message(mailing_list_t *mailing_list, char *message) {
  if (mailing_list == NULL || message == NULL) {
    return -1;
  }

  for (int i = 0; i < mailing_list->num_subscribers; i++) {
    if (mailing_list->subscribers[i].subscribed) {
      printf("Sending message to %s: %s\n", mailing_list->subscribers[i].email_address, message);
    }
  }

  return 0;
}

// Print the subscribers on a mailing list
void print_subscribers(mailing_list_t *mailing_list) {
  if (mailing_list == NULL) {
    return;
  }

  printf("Subscribers:\n");
  for (int i = 0; i < mailing_list->num_subscribers; i++) {
    printf("  %s\n", mailing_list->subscribers[i].email_address);
  }
}

int main() {
  // Create a new mailing list
  mailing_list_t *mailing_list = create_mailing_list();

  // Add some subscribers to the mailing list
  add_subscriber(mailing_list, "john@example.com");
  add_subscriber(mailing_list, "jane@example.com");
  add_subscriber(mailing_list, "bob@example.com");

  // Print the subscribers on the mailing list
  print_subscribers(mailing_list);

  // Send a message to all subscribers on the mailing list
  send_message(mailing_list, "Hello, subscribers!");

  // Remove a subscriber from the mailing list
  remove_subscriber(mailing_list, "bob@example.com");

  // Print the subscribers on the mailing list
  print_subscribers(mailing_list);

  // Free the mailing list
  free_mailing_list(mailing_list);

  return 0;
}