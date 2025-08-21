//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 32
#define MAX_NUMBER_LENGTH 16
#define MAX_CONTACTS 100

typedef struct {
  char name[MAX_NAME_LENGTH];
  char number[MAX_NUMBER_LENGTH];
} contact;

contact contacts[MAX_CONTACTS];
int num_contacts = 0;

void add_contact(char *name, char *number) {
  if (num_contacts >= MAX_CONTACTS) {
    printf("Error: Phone book is full.\n");
    return;
  }

  strcpy(contacts[num_contacts].name, name);
  strcpy(contacts[num_contacts].number, number);
  num_contacts++;
}

void print_contacts() {
  for (int i = 0; i < num_contacts; i++) {
    printf("%s: %s\n", contacts[i].name, contacts[i].number);
  }
}

void search_contact(char *name) {
  for (int i = 0; i < num_contacts; i++) {
    if (strcmp(contacts[i].name, name) == 0) {
      printf("Found contact: %s %s\n", contacts[i].name, contacts[i].number);
      return;
    }
  }

  printf("Contact not found.\n");
}

void delete_contact(char *name) {
  for (int i = 0; i < num_contacts; i++) {
    if (strcmp(contacts[i].name, name) == 0) {
      for (int j = i; j < num_contacts - 1; j++) {
        contacts[j] = contacts[j + 1];
      }

      num_contacts--;
      printf("Contact deleted.\n");
      return;
    }
  }

  printf("Contact not found.\n");
}

int main() {
  char input[100];
  char name[MAX_NAME_LENGTH];
  char number[MAX_NUMBER_LENGTH];

  while (1) {
    printf("> ");
    fgets(input, sizeof(input), stdin);

    if (strcmp(input, "add\n") == 0) {
      printf("Enter name: ");
      fgets(name, sizeof(name), stdin);
      name[strlen(name) - 1] = '\0';

      printf("Enter number: ");
      fgets(number, sizeof(number), stdin);
      number[strlen(number) - 1] = '\0';

      add_contact(name, number);
    } else if (strcmp(input, "print\n") == 0) {
      print_contacts();
    } else if (strcmp(input, "search\n") == 0) {
      printf("Enter name to search for: ");
      fgets(name, sizeof(name), stdin);
      name[strlen(name) - 1] = '\0';

      search_contact(name);
    } else if (strcmp(input, "delete\n") == 0) {
      printf("Enter name to delete: ");
      fgets(name, sizeof(name), stdin);
      name[strlen(name) - 1] = '\0';

      delete_contact(name);
    } else if (strcmp(input, "quit\n") == 0) {
      break;
    } else {
      printf("Invalid command.\n");
    }
  }

  return 0;
}