//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MAILING_LIST 100
#define MAX_SUBJECT_LENGTH 50
#define MAX_MESSAGE_LENGTH 100

struct mailing_list {
  char name[MAX_MAILING_LIST][MAX_SUBJECT_LENGTH];
  char message[MAX_MAILING_LIST][MAX_MESSAGE_LENGTH];
};

void add_to_mailing_list(struct mailing_list *list, char *name, char *message) {
  int i;
  for (i = 0; i < MAX_MAILING_LIST; i++) {
    if (list->name[i][0] == '\0') {
      strcpy(list->name[i], name);
      strcpy(list->message[i], message);
      break;
    }
  }
}

void send_mailing_list(struct mailing_list *list) {
  int i;
  for (i = 0; i < MAX_MAILING_LIST; i++) {
    if (list->name[i][0] != '\0') {
      printf("Sending message to %s:\n%s\n", list->name[i], list->message[i]);
    }
  }
}

int main() {
  struct mailing_list list;
  char name[MAX_SUBJECT_LENGTH];
  char message[MAX_MESSAGE_LENGTH];
  int i;

  for (i = 0; i < MAX_MAILING_LIST; i++) {
    list.name[i][0] = '\0';
    list.message[i][0] = '\0';
  }

  printf("Enter the name and message for the first email: ");
  scanf("%s %[^\n]", name, message);
  add_to_mailing_list(&list, name, message);

  printf("Enter the name and message for the second email: ");
  scanf("%s %[^\n]", name, message);
  add_to_mailing_list(&list, name, message);

  printf("Enter the name and message for the third email: ");
  scanf("%s %[^\n]", name, message);
  add_to_mailing_list(&list, name, message);

  send_mailing_list(&list);

  return 0;
}