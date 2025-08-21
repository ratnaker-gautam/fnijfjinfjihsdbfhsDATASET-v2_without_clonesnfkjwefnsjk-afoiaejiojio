//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct contact {
  char *name;
  char *phone;
  struct contact *next;
};

struct contact *head = NULL;
struct contact *tail = NULL;

void add_contact(char *name, char *phone) {
  struct contact *new_contact = malloc(sizeof(struct contact));
  if (new_contact == NULL) {
    perror("malloc");
    exit(1);
  }
  new_contact->name = malloc(strlen(name) + 1);
  if (new_contact->name == NULL) {
    perror("malloc");
    exit(1);
  }
  strcpy(new_contact->name, name);
  new_contact->phone = malloc(strlen(phone) + 1);
  if (new_contact->phone == NULL) {
    perror("malloc");
    exit(1);
  }
  strcpy(new_contact->phone, phone);
  if (head == NULL) {
    head = new_contact;
    tail = new_contact;
  } else {
    tail->next = new_contact;
    tail = new_contact;
  }
  new_contact->next = NULL;
}

void print_contacts() {
  struct contact *current = head;
  while (current != NULL) {
    printf("%s: %s\n", current->name, current->phone);
    current = current->next;
  }
}

void free_contacts() {
  struct contact *current = head;
  while (current != NULL) {
    struct contact *next = current->next;
    free(current->name);
    free(current->phone);
    free(current);
    current = next;
  }
  head = NULL;
  tail = NULL;
}

int main() {
  add_contact("John Doe", "555-1212");
  add_contact("Jane Doe", "555-1213");
  add_contact("Jim Doe", "555-1214");
  print_contacts();
  free_contacts();
  return 0;
}