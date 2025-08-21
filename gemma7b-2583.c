//Gemma-7B DATASET v1.0 Category: Mailing list manager ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_LIST_LENGTH 10

typedef struct Contact {
  char name[MAX_NAME_LENGTH];
  char list[MAX_LIST_LENGTH];
  int list_size;
} Contact;

Contact contacts[MAX_NAME_LENGTH];

void add_contact(char *name, char *list, int list_size) {
  int i;
  for (i = 0; i < MAX_NAME_LENGTH; i++) {
    if (contacts[i].name[0] == '\0') {
      strcpy(contacts[i].name, name);
      contacts[i].list_size = list_size;
      strcpy(contacts[i].list, list);
      return;
    }
  }
  printf("Error: No more space for contacts.\n");
}

void print_contacts() {
  int i;
  for (i = 0; i < MAX_NAME_LENGTH; i++) {
    if (contacts[i].name[0] != '\0') {
      printf("Name: %s\n", contacts[i].name);
      printf("List: ");
      int j;
      for (j = 0; j < contacts[i].list_size; j++) {
        printf("%s ", contacts[i].list[j]);
      }
      printf("\n");
    }
  }
}

int main() {
  add_contact("Romeo", "Montague", 2);
  add_contact("Juliet", "Capulet", 3);
  add_contact("Benvolio", "Montague", 1);
  add_contact("Tybalt", "Capulet", 2);

  print_contacts();

  return 0;
}