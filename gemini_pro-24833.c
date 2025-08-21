//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
  char name[50];
  char phone_number[20];
  char email[50];
} contact;

// Define the global array of contacts
contact contacts[MAX_CONTACTS];

// Define the current number of contacts
int num_contacts = 0;

// Function to add a new contact
void add_contact(char *name, char *phone_number, char *email) {
  // Check if the maximum number of contacts has been reached
  if (num_contacts == MAX_CONTACTS) {
    printf("Error: The maximum number of contacts has been reached.\n");
    return;
  }

  // Copy the contact information into the global array
  strcpy(contacts[num_contacts].name, name);
  strcpy(contacts[num_contacts].phone_number, phone_number);
  strcpy(contacts[num_contacts].email, email);

  // Increment the current number of contacts
  num_contacts++;
}

// Function to search for a contact by name
int search_contact(char *name) {
  // Loop through the global array of contacts
  for (int i = 0; i < num_contacts; i++) {
    // Check if the contact name matches the search term
    if (strcmp(contacts[i].name, name) == 0) {
      // Return the index of the contact
      return i;
    }
  }

  // Return -1 if the contact was not found
  return -1;
}

// Function to print the details of a contact
void print_contact(int index) {
  // Check if the index is valid
  if (index < 0 || index >= num_contacts) {
    printf("Error: Invalid contact index.\n");
    return;
  }

  // Print the contact details
  printf("Name: %s\n", contacts[index].name);
  printf("Phone number: %s\n", contacts[index].phone_number);
  printf("Email: %s\n", contacts[index].email);
}

// Function to delete a contact by index
void delete_contact(int index) {
  // Check if the index is valid
  if (index < 0 || index >= num_contacts) {
    printf("Error: Invalid contact index.\n");
    return;
  }

  // Shift the contacts after the deleted contact to the left
  for (int i = index + 1; i < num_contacts; i++) {
    contacts[i - 1] = contacts[i];
  }

  // Decrement the current number of contacts
  num_contacts--;
}

// Function to print the menu
void print_menu() {
  printf("1. Add a new contact\n");
  printf("2. Search for a contact\n");
  printf("3. Print the details of a contact\n");
  printf("4. Delete a contact\n");
  printf("5. Quit\n");
}

// Main function
int main() {
  // Add some initial contacts to the phone book
  add_contact("John Doe", "555-123-4567", "john.doe@example.com");
  add_contact("Jane Doe", "555-234-5678", "jane.doe@example.com");
  add_contact("John Smith", "555-345-6789", "john.smith@example.com");

  // Print the menu
  print_menu();

  // Get the user's choice
  int choice;
  scanf("%d", &choice);

  // Loop until the user quits
  while (choice != 5) {
    // Handle the user's choice
    switch (choice) {
      case 1:
        // Add a new contact
        char name[50], phone_number[20], email[50];
        printf("Enter the contact's name: ");
        scanf("%s", name);
        printf("Enter the contact's phone number: ");
        scanf("%s", phone_number);
        printf("Enter the contact's email address: ");
        scanf("%s", email);
        add_contact(name, phone_number, email);
        break;
      case 2:
        // Search for a contact
        char search_term[50];
        printf("Enter the contact's name: ");
        scanf("%s", search_term);
        int index = search_contact(search_term);
        if (index == -1) {
          printf("Contact not found.\n");
        } else {
          print_contact(index);
        }
        break;
      case 3:
        // Print the details of a contact
        int contact_index;
        printf("Enter the contact's index: ");
        scanf("%d", &contact_index);
        print_contact(contact_index);
        break;
      case 4:
        // Delete a contact
        int delete_index;
        printf("Enter the contact's index: ");
        scanf("%d", &delete_index);
        delete_contact(delete_index);
        break;
      default:
        // Invalid choice
        printf("Invalid choice.\n");
    }

    // Print the menu again
    print_menu();

    // Get the user's choice
    scanf("%d", &choice);
  }

  return 0;
}