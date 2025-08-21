//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to store contact information
struct Contact {
  char name[50];
  char phone_number[15];
  char email[50];
};

// Function to print a contact
void print_contact(struct Contact contact) {
  printf("%s: %s - %s\n", contact.name, contact.phone_number, contact.email);
}

// Function to search for a contact by name
struct Contact *search_contact(struct Contact *contacts, int num_contacts, char *name) {
  for (int i = 0; i < num_contacts; i++) {
    if (strcmp(contacts[i].name, name) == 0) {
      return &contacts[i];
    }
  }
  return NULL;
}

// Function to add a new contact
void add_contact(struct Contact *contacts, int *num_contacts, struct Contact new_contact) {
  contacts[*num_contacts] = new_contact;
  (*num_contacts)++;
}

// Function to delete a contact
void delete_contact(struct Contact *contacts, int *num_contacts, char *name) {
  for (int i = 0; i < *num_contacts; i++) {
    if (strcmp(contacts[i].name, name) == 0) {
      for (int j = i; j < *num_contacts; j++) {
        contacts[j] = contacts[j + 1];
      }
      (*num_contacts)--;
      break;
    }
  }
}

int main() {
  struct Contact contacts[100];
  int num_contacts = 0;

  // Add some contacts
  add_contact(contacts, &num_contacts, (struct Contact){"John", "555-1234", "john@example.com"});
  add_contact(contacts, &num_contacts, (struct Contact){"Jane", "555-5678", "jane@example.com"});
  add_contact(contacts, &num_contacts, (struct Contact){"Bob", "555-9012", "bob@example.com"});

  // Search for a contact
  struct Contact *contact = search_contact(contacts, num_contacts, "Jane");
  if (contact != NULL) {
    print_contact(*contact);
  }

  // Delete a contact
  delete_contact(contacts, &num_contacts, "Bob");

  // Print all contacts
  for (int i = 0; i < num_contacts; i++) {
    print_contact(contacts[i]);
  }

  return 0;
}