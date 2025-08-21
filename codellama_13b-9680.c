//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 32
#define MAX_EMAIL_LEN 64
#define MAX_LIST_SIZE 100

typedef struct {
  char name[MAX_NAME_LEN];
  char email[MAX_EMAIL_LEN];
} Subscriber;

typedef struct {
  Subscriber subscribers[MAX_LIST_SIZE];
  int num_subscribers;
} MailingList;

void add_subscriber(MailingList *list, const char *name, const char *email) {
  if (list->num_subscribers >= MAX_LIST_SIZE) {
    printf("List is full, cannot add more subscribers.\n");
    return;
  }
  strcpy(list->subscribers[list->num_subscribers].name, name);
  strcpy(list->subscribers[list->num_subscribers].email, email);
  list->num_subscribers++;
}

void remove_subscriber(MailingList *list, const char *name) {
  int i;
  for (i = 0; i < list->num_subscribers; i++) {
    if (strcmp(list->subscribers[i].name, name) == 0) {
      list->subscribers[i] = list->subscribers[list->num_subscribers - 1];
      list->num_subscribers--;
      break;
    }
  }
}

void send_mailing_list(MailingList *list, const char *subject, const char *body) {
  int i;
  for (i = 0; i < list->num_subscribers; i++) {
    printf("Sending email to %s...\n", list->subscribers[i].name);
    // Send email using list->subscribers[i].email as the recipient
  }
}

int main() {
  MailingList list;
  list.num_subscribers = 0;

  add_subscriber(&list, "John", "john@example.com");
  add_subscriber(&list, "Jane", "jane@example.com");
  add_subscriber(&list, "Bob", "bob@example.com");

  send_mailing_list(&list, "Hello from the mailing list", "This is a test message.");

  remove_subscriber(&list, "Jane");

  send_mailing_list(&list, "Goodbye from the mailing list", "This is a test message.");

  return 0;
}