//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: optimized
// mailing_list_manager.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LENGTH 100

struct subscriber {
  char name[MAX_EMAIL_LENGTH];
  char email[MAX_EMAIL_LENGTH];
};

void add_subscriber(struct subscriber *subscribers, int *num_subscribers, char *name, char *email) {
  if (*num_subscribers < MAX_SUBSCRIBERS) {
    strcpy(subscribers[*num_subscribers].name, name);
    strcpy(subscribers[*num_subscribers].email, email);
    (*num_subscribers)++;
  }
}

void remove_subscriber(struct subscriber *subscribers, int *num_subscribers, char *name) {
  int i;
  for (i = 0; i < *num_subscribers; i++) {
    if (strcmp(subscribers[i].name, name) == 0) {
      (*num_subscribers)--;
      memmove(&subscribers[i], &subscribers[i + 1], (*num_subscribers - i) * sizeof(struct subscriber));
      break;
    }
  }
}

void send_mail(struct subscriber *subscribers, int num_subscribers, char *subject, char *body) {
  int i;
  for (i = 0; i < num_subscribers; i++) {
    printf("Sending email to %s <%s>\n", subscribers[i].name, subscribers[i].email);
    // send email code goes here
  }
}

int main() {
  struct subscriber subscribers[MAX_SUBSCRIBERS];
  int num_subscribers = 0;
  char name[MAX_EMAIL_LENGTH], email[MAX_EMAIL_LENGTH];

  // add subscribers
  add_subscriber(subscribers, &num_subscribers, "John Doe", "johndoe@example.com");
  add_subscriber(subscribers, &num_subscribers, "Jane Doe", "janedoe@example.com");

  // remove a subscriber
  remove_subscriber(subscribers, &num_subscribers, "Jane Doe");

  // send mail to all subscribers
  send_mail(subscribers, num_subscribers, "New Year's Eve Party", "Join us for a night of fun and dancing!");

  return 0;
}