//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_SUBJECT_LENGTH 64
#define MAX_BODY_LENGTH 1024

struct email {
  char sender[MAX_EMAIL_LENGTH];
  char recipient[MAX_EMAIL_LENGTH];
  char subject[MAX_SUBJECT_LENGTH];
  char body[MAX_BODY_LENGTH];
};

struct email_client {
  struct email inbox[100];
  int inbox_count;
  struct email outbox[100];
  int outbox_count;
};

void send_email(struct email_client *client, struct email *email) {
  // Send the email to the recipient
  printf("Sending email to: %s\n", email->recipient);
  printf("Subject: %s\n", email->subject);
  printf("Body: %s\n", email->body);

  // Add the email to the outbox
  client->outbox[client->outbox_count] = *email;
  client->outbox_count++;
}

void receive_email(struct email_client *client, struct email *email) {
  // Receive the email from the sender
  printf("Receiving email from: %s\n", email->sender);
  printf("Subject: %s\n", email->subject);
  printf("Body: %s\n", email->body);

  // Add the email to the inbox
  client->inbox[client->inbox_count] = *email;
  client->inbox_count++;
}

void read_email(struct email_client *client, int index) {
  // Read the email from the inbox or outbox
  struct email *email;
  if (index < client->inbox_count) {
    email = &client->inbox[index];
  } else if (index < client->inbox_count + client->outbox_count) {
    email = &client->outbox[index - client->inbox_count];
  } else {
    printf("Invalid email index\n");
    return;
  }

  // Print the email
  printf("From: %s\n", email->sender);
  printf("To: %s\n", email->recipient);
  printf("Subject: %s\n", email->subject);
  printf("Body: %s\n", email->body);
}

void delete_email(struct email_client *client, int index) {
  // Delete the email from the inbox or outbox
  if (index < client->inbox_count) {
    client->inbox_count--;
    for (int i = index; i < client->inbox_count; i++) {
      client->inbox[i] = client->inbox[i + 1];
    }
  } else if (index < client->inbox_count + client->outbox_count) {
    client->outbox_count--;
    for (int i = index - client->inbox_count; i < client->outbox_count; i++) {
      client->outbox[i] = client->outbox[i + 1];
    }
  } else {
    printf("Invalid email index\n");
    return;
  }
}

int main() {
  // Create an email client
  struct email_client client;
  client.inbox_count = 0;
  client.outbox_count = 0;

  // Send an email
  struct email email;
  strcpy(email.sender, "me@example.com");
  strcpy(email.recipient, "you@example.com");
  strcpy(email.subject, "Hello!");
  strcpy(email.body, "This is an email.");
  send_email(&client, &email);

  // Receive an email
  strcpy(email.sender, "you@example.com");
  strcpy(email.recipient, "me@example.com");
  strcpy(email.subject, "Re: Hello!");
  strcpy(email.body, "This is a reply.");
  receive_email(&client, &email);

  // Read the email
  read_email(&client, 0);

  // Delete the email
  delete_email(&client, 0);

  return 0;
}