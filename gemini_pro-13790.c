//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50

typedef struct mailing_list {
  char name[MAX_NAME_LENGTH];
  char email[MAX_EMAIL_LENGTH];
  struct mailing_list *next;
} mailing_list;

mailing_list *head = NULL;

void add_subscriber(char *name, char *email) {
  mailing_list *new_subscriber = malloc(sizeof(mailing_list));
  if (new_subscriber == NULL) {
    printf("Error: Could not allocate memory for new subscriber.\n");
    return;
  }
  strncpy(new_subscriber->name, name, MAX_NAME_LENGTH);
  strncpy(new_subscriber->email, email, MAX_EMAIL_LENGTH);
  new_subscriber->next = head;
  head = new_subscriber;
}

void remove_subscriber(char *name) {
  mailing_list *current = head;
  mailing_list *previous = NULL;
  while (current != NULL) {
    if (strcmp(current->name, name) == 0) {
      if (previous == NULL) {
        head = current->next;
      } else {
        previous->next = current->next;
      }
      free(current);
      return;
    }
    previous = current;
    current = current->next;
  }
  printf("Error: Subscriber not found.\n");
}

void print_mailing_list() {
  mailing_list *current = head;
  while (current != NULL) {
    printf("%s <%s>\n", current->name, current->email);
    current = current->next;
  }
}

int main() {
  add_subscriber("John Doe", "johndoe@example.com");
  add_subscriber("Jane Doe", "janedoe@example.com");
  add_subscriber("Bob Smith", "bobsmith@example.com");
  print_mailing_list();
  printf("\n");
  remove_subscriber("John Doe");
  print_mailing_list();
  return 0;
}