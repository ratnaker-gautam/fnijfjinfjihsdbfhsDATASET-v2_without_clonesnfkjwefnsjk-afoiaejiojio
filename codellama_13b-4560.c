//Code Llama-13B DATASET v1.0 Category: Email Client ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures for Email and Email List
typedef struct {
  char subject[50];
  char sender[50];
  char receiver[50];
  char message[50];
} Email;

typedef struct {
  Email* emails;
  int num_emails;
} EmailList;

// Functions for Email Client
void create_email(Email* email, char* subject, char* sender, char* receiver, char* message) {
  strcpy(email->subject, subject);
  strcpy(email->sender, sender);
  strcpy(email->receiver, receiver);
  strcpy(email->message, message);
}

void send_email(Email* email) {
  printf("Sending email to %s\n", email->receiver);
  printf("Subject: %s\n", email->subject);
  printf("Sender: %s\n", email->sender);
  printf("Message: %s\n", email->message);
}

void receive_email(Email* email) {
  printf("Receiving email from %s\n", email->sender);
  printf("Subject: %s\n", email->subject);
  printf("Receiver: %s\n", email->receiver);
  printf("Message: %s\n", email->message);
}

void delete_email(Email* email) {
  printf("Deleting email from %s\n", email->sender);
  printf("Subject: %s\n", email->subject);
  printf("Receiver: %s\n", email->receiver);
  printf("Message: %s\n", email->message);
}

int main() {
  // Create an email
  Email email;
  create_email(&email, "Hello", "John", "Jane", "How are you?");

  // Send the email
  send_email(&email);

  // Receive the email
  receive_email(&email);

  // Delete the email
  delete_email(&email);

  return 0;
}