//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// define the structure of a subscriber
typedef struct subscriber {
  char name[50];
  char email[50];
} subscriber;

// create an array of subscribers
subscriber subscribers[MAX_SUBSCRIBERS];

// create a counter for the number of subscribers
int num_subscribers = 0;

// add a subscriber to the list
void add_subscriber(char *name, char *email) {
  // check if the list is full
  if (num_subscribers >= MAX_SUBSCRIBERS) {
    printf("Error: the list is full\n");
    return;
  }

  // copy the name and email into the array
  strcpy(subscribers[num_subscribers].name, name);
  strcpy(subscribers[num_subscribers].email, email);

  // increment the number of subscribers
  num_subscribers++;
}

// remove a subscriber from the list
void remove_subscriber(char *name) {
  // find the subscriber by name
  int i;
  for (i = 0; i < num_subscribers; i++) {
    if (strcmp(subscribers[i].name, name) == 0) {
      break;
    }
  }

  // if the subscriber was not found, return
  if (i == num_subscribers) {
    printf("Error: the subscriber was not found\n");
    return;
  }

  // move the subscribers after the one to be removed up one
  for (i++; i < num_subscribers; i++) {
    subscribers[i - 1] = subscribers[i];
  }

  // decrement the number of subscribers
  num_subscribers--;
}

// send a message to all subscribers
void send_message(char *message) {
  // iterate over the subscribers
  int i;
  for (i = 0; i < num_subscribers; i++) {
    // send the message to the subscriber
    printf("Sending message to %s (%s)\n", subscribers[i].name, subscribers[i].email);
  }
}

// print the list of subscribers
void print_subscribers() {
  // iterate over the subscribers
  int i;
  for (i = 0; i < num_subscribers; i++) {
    // print the subscriber's name and email
    printf("%s (%s)\n", subscribers[i].name, subscribers[i].email);
  }
}

// main function
int main() {
  // add some subscribers to the list
  add_subscriber("John Doe", "john.doe@example.com");
  add_subscriber("Jane Smith", "jane.smith@example.com");

  // send a message to all subscribers
  send_message("Hello, subscribers!");

  // print the list of subscribers
  print_subscribers();

  // remove a subscriber from the list
  remove_subscriber("Jane Smith");

  // print the list of subscribers again
  print_subscribers();

  return 0;
}