//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 50
#define MAX_SUBS 50

struct subscriber {
  char name[MAX_NAME_LEN];
  char email[MAX_EMAIL_LEN];
};

struct mailing_list {
  struct subscriber subs[MAX_SUBS];
  int num_subs;
};

void add_subscriber(struct mailing_list *list, char *name, char *email) {
  if (list->num_subs == MAX_SUBS) {
    printf("Error: mailing list is full.\n");
    return;
  }

  strcpy(list->subs[list->num_subs].name, name);
  strcpy(list->subs[list->num_subs].email, email);
  list->num_subs++;
}

void remove_subscriber(struct mailing_list *list, char *email) {
  int i;

  for (i = 0; i < list->num_subs; i++) {
    if (strcmp(list->subs[i].email, email) == 0) {
      break;
    }
  }

  if (i == list->num_subs) {
    printf("Error: subscriber not found.\n");
    return;
  }

  memmove(&list->subs[i], &list->subs[i + 1],
      (list->num_subs - i - 1) * sizeof(struct subscriber));
  list->num_subs--;
}

void print_mailing_list(struct mailing_list *list) {
  int i;

  for (i = 0; i < list->num_subs; i++) {
    printf("%s <%s>\n", list->subs[i].name, list->subs[i].email);
  }
}

int main() {
  struct mailing_list list;

  list.num_subs = 0;

  add_subscriber(&list, "John Doe", "john.doe@example.com");
  add_subscriber(&list, "Jane Doe", "jane.doe@example.com");
  add_subscriber(&list, "Bob Smith", "bob.smith@example.com");

  print_mailing_list(&list);

  remove_subscriber(&list, "jane.doe@example.com");

  print_mailing_list(&list);

  return 0;
}