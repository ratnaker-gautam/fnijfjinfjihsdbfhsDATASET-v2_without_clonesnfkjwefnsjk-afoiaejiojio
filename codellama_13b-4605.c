//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EMAILS 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

struct mailing_list {
  char name[MAX_NAME_LENGTH];
  char email[MAX_EMAIL_LENGTH];
};

void add_to_list(struct mailing_list* list, int list_size, char* name, char* email) {
  if (list_size >= MAX_EMAILS) {
    printf("Error: Mailing list is full.\n");
    return;
  }

  strcpy(list[list_size].name, name);
  strcpy(list[list_size].email, email);

  list_size++;
}

void remove_from_list(struct mailing_list* list, int list_size, char* name) {
  int i;
  for (i = 0; i < list_size; i++) {
    if (strcmp(list[i].name, name) == 0) {
      list[i] = list[list_size - 1];
      list_size--;
      return;
    }
  }
  printf("Error: Name not found in list.\n");
}

void send_email(struct mailing_list* list, int list_size) {
  int i;
  for (i = 0; i < list_size; i++) {
    printf("Sending email to %s at %s...\n", list[i].name, list[i].email);
    // send email here
  }
}

int main() {
  struct mailing_list list[MAX_EMAILS];
  int list_size = 0;

  add_to_list(list, list_size, "John Doe", "johndoe@example.com");
  add_to_list(list, list_size, "Jane Doe", "janedoe@example.com");
  add_to_list(list, list_size, "Bob Johnson", "bobjohnson@example.com");

  remove_from_list(list, list_size, "Bob Johnson");

  send_email(list, list_size);

  return 0;
}