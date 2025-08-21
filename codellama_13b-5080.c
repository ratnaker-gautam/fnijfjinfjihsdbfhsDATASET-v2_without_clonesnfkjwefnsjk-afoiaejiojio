//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: expert-level
/*
 * MailingListManager.c
 *
 * A simple mailing list manager program in C.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MAILING_LIST_SIZE 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
  char name[MAX_EMAIL_LENGTH];
  char email[MAX_EMAIL_LENGTH];
} MailingListEntry;

void add_mailing_list_entry(MailingListEntry *mailing_list, int mailing_list_size, char *name, char *email) {
  if (mailing_list_size >= MAX_MAILING_LIST_SIZE) {
    printf("Mailing list is full.\n");
    return;
  }
  strcpy(mailing_list[mailing_list_size].name, name);
  strcpy(mailing_list[mailing_list_size].email, email);
  mailing_list_size++;
}

void remove_mailing_list_entry(MailingListEntry *mailing_list, int mailing_list_size, char *name) {
  for (int i = 0; i < mailing_list_size; i++) {
    if (strcmp(mailing_list[i].name, name) == 0) {
      for (int j = i; j < mailing_list_size - 1; j++) {
        mailing_list[j] = mailing_list[j + 1];
      }
      mailing_list_size--;
      break;
    }
  }
}

void print_mailing_list(MailingListEntry *mailing_list, int mailing_list_size) {
  printf("Mailing list:\n");
  for (int i = 0; i < mailing_list_size; i++) {
    printf("%d. %s <%s>\n", i + 1, mailing_list[i].name, mailing_list[i].email);
  }
}

void send_mailing_list(MailingListEntry *mailing_list, int mailing_list_size) {
  for (int i = 0; i < mailing_list_size; i++) {
    printf("Sending email to %s <%s>\n", mailing_list[i].name, mailing_list[i].email);
  }
}

int main(void) {
  MailingListEntry mailing_list[MAX_MAILING_LIST_SIZE];
  int mailing_list_size = 0;

  add_mailing_list_entry(mailing_list, mailing_list_size, "John Doe", "john.doe@example.com");
  add_mailing_list_entry(mailing_list, mailing_list_size, "Jane Doe", "jane.doe@example.com");
  add_mailing_list_entry(mailing_list, mailing_list_size, "Jim Smith", "jim.smith@example.com");

  remove_mailing_list_entry(mailing_list, mailing_list_size, "Jim Smith");

  print_mailing_list(mailing_list, mailing_list_size);

  send_mailing_list(mailing_list, mailing_list_size);

  return 0;
}