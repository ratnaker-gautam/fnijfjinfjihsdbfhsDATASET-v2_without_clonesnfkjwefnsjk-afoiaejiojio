//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of subscribers and messages
#define MAX_SUBSCRIBERS 100
#define MAX_MESSAGES 1000

// Define the structure of a subscriber
typedef struct {
  char name[50];
  char email[50];
} subscriber;

// Define the structure of a message
typedef struct {
  char subject[50];
  char body[1000];
} message;

// Define the mailing list
subscriber subscribers[MAX_SUBSCRIBERS];
message messages[MAX_MESSAGES];

// Initialize the mailing list
int num_subscribers = 0;
int num_messages = 0;

// Add a subscriber to the mailing list
void add_subscriber(char *name, char *email) {
  strcpy(subscribers[num_subscribers].name, name);
  strcpy(subscribers[num_subscribers].email, email);
  num_subscribers++;
}

// Add a message to the mailing list
void add_message(char *subject, char *body) {
  strcpy(messages[num_messages].subject, subject);
  strcpy(messages[num_messages].body, body);
  num_messages++;
}

// Send a message to all subscribers
void send_message(char *subject, char *body) {
  for (int i = 0; i < num_subscribers; i++) {
    printf("To: %s <%s>\n", subscribers[i].name, subscribers[i].email);
    printf("Subject: %s\n", subject);
    printf("Body: %s\n", body);
  }
}

// Print the mailing list
void print_mailing_list() {
  printf("Mailing List:\n");
  for (int i = 0; i < num_subscribers; i++) {
    printf("  %s <%s>\n", subscribers[i].name, subscribers[i].email);
  }
}

// Main function
int main() {
  // Add some subscribers to the mailing list
  add_subscriber("John Doe", "johndoe@example.com");
  add_subscriber("Jane Doe", "janedoe@example.com");

  // Add some messages to the mailing list
  add_message("Hello, world!", "This is a test message.");
  add_message("Another message", "This is another test message.");

  // Send a message to all subscribers
  send_message("Important announcement", "This is an important announcement.");

  // Print the mailing list
  print_mailing_list();

  return 0;
}