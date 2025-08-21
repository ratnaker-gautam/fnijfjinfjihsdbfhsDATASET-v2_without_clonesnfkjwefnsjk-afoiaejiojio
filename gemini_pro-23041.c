//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
  char name[50];
  char phone[20];
  char email[50];
} contact;

// Define the phone book as an array of contacts
contact phone_book[MAX_CONTACTS];

// Define the number of contacts in the phone book
int num_contacts = 0;

// Function to add a contact to the phone book
void add_contact(char *name, char *phone, char *email) {
  // Check if the phone book is full
  if (num_contacts >= MAX_CONTACTS) {
    printf("Error: Phone book is full.\n");
    return;
  }

  // Add the contact to the phone book
  strcpy(phone_book[num_contacts].name, name);
  strcpy(phone_book[num_contacts].phone, phone);
  strcpy(phone_book[num_contacts].email, email);

  // Increment the number of contacts
  num_contacts++;
}

// Function to find a contact in the phone book
contact *find_contact(char *name) {
  // Iterate over the contacts in the phone book
  for (int i = 0; i < num_contacts; i++) {
    // Check if the contact's name matches the given name
    if (strcmp(phone_book[i].name, name) == 0) {
      // Return the contact
      return &phone_book[i];
    }
  }

  // Return NULL if the contact was not found
  return NULL;
}

// Function to print the phone book
void print_phone_book() {
  // Iterate over the contacts in the phone book
  for (int i = 0; i < num_contacts; i++) {
    // Print the contact's information
    printf("%s\n", phone_book[i].name);
    printf("%s\n", phone_book[i].phone);
    printf("%s\n", phone_book[i].email);
    printf("\n");
  }
}

// Function to get a string from the user
char *get_string(char *prompt) {
  // Allocate memory for the string
  char *string = malloc(100);

  // Prompt the user for the string
  printf("%s", prompt);

  // Get the string from the user
  scanf("%s", string);

  // Return the string
  return string;
}

// Main function
int main() {
  // Add some contacts to the phone book
  add_contact("John Doe", "555-1212", "john.doe@example.com");
  add_contact("Jane Smith", "555-1213", "jane.smith@example.com");
  add_contact("Bill Jones", "555-1214", "bill.jones@example.com");

  // Print the phone book
  print_phone_book();

  // Get a name from the user
  char *name = get_string("Enter a name: ");

  // Find the contact in the phone book
  contact *contact = find_contact(name);

  // If the contact was found, print the contact's information
  if (contact != NULL) {
    printf("Name: %s\n", contact->name);
    printf("Phone: %s\n", contact->phone);
    printf("Email: %s\n", contact->email);
  } else {
    printf("Contact not found.\n");
  }

  // Free the memory allocated for the name
  free(name);

  return 0;
}