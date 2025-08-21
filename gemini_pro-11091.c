//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct Contact {
  char name[50];
  char number[20];
  char email[50];
  bool is_favorite;
} Contact;

// Declare the array of contacts
Contact contacts[MAX_CONTACTS];

// Declare the number of contacts
int num_contacts = 0;

// Function to add a contact
void add_contact() {
  // Get the name of the contact
  printf("Enter the name of the contact: ");
  scanf("%s", contacts[num_contacts].name);

  // Get the number of the contact
  printf("Enter the number of the contact: ");
  scanf("%s", contacts[num_contacts].number);

  // Get the email of the contact
  printf("Enter the email of the contact: ");
  scanf("%s", contacts[num_contacts].email);

  // Set the favorite status of the contact
  contacts[num_contacts].is_favorite = false;

  // Increment the number of contacts
  num_contacts++;
}

// Function to print a contact
void print_contact(Contact contact) {
  printf("Name: %s\n", contact.name);
  printf("Number: %s\n", contact.number);
  printf("Email: %s\n", contact.email);
  printf("Favorite: %s\n", contact.is_favorite ? "Yes" : "No");
  printf("\n");
}

// Function to print all contacts
void print_all_contacts() {
  for (int i = 0; i < num_contacts; i++) {
    print_contact(contacts[i]);
  }
}

// Function to search for a contact by name
Contact* search_contact_by_name(char* name) {
  for (int i = 0; i < num_contacts; i++) {
    if (strcmp(contacts[i].name, name) == 0) {
      return &contacts[i];
    }
  }

  return NULL;
}

// Function to delete a contact by name
void delete_contact_by_name(char* name) {
  for (int i = 0; i < num_contacts; i++) {
    if (strcmp(contacts[i].name, name) == 0) {
      for (int j = i + 1; j < num_contacts; j++) {
        contacts[j - 1] = contacts[j];
      }

      num_contacts--;
      break;
    }
  }
}

// Function to print the menu
void print_menu() {
  printf("** Phone Book **\n");
  printf("1. Add Contact\n");
  printf("2. Print All Contacts\n");
  printf("3. Search for Contact\n");
  printf("4. Delete Contact\n");
  printf("5. Quit\n");
}

// Function to get the user input
int get_user_input() {
  int input;
  scanf("%d", &input);
  return input;
}

// Function to run the phone book
void run_phone_book() {
  while (true) {
    print_menu();

    int input = get_user_input();

    switch (input) {
      case 1:
        add_contact();
        break;
      case 2:
        print_all_contacts();
        break;
      case 3:
        char name[50];
        printf("Enter the name of the contact you want to search for: ");
        scanf("%s", name);

        Contact* contact = search_contact_by_name(name);

        if (contact != NULL) {
          print_contact(*contact);
        } else {
          printf("Contact not found\n");
        }
        break;
      case 4:
        char nameToRemove[50];
        printf("Enter the name of the contact you want to delete: ");
        scanf("%s", nameToRemove);

        delete_contact_by_name(nameToRemove);
        break;
      case 5:
        exit(0);
      default:
        printf("Invalid input\n");
    }
  }
}

int main() {
  run_phone_book();
  return 0;
}