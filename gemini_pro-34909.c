//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct {
  char name[50];
  char phone[20];
} Contact;

// Define the phone book
Contact phoneBook[MAX_CONTACTS];

// Define the current number of contacts
int numContacts = 0;

// Function to add a contact to the phone book
void addContact(char *name, char *phone) {
  // Check if the phone book is full
  if (numContacts == MAX_CONTACTS) {
    printf("Phone book is full!\n");
    return;
  }

  // Copy the name and phone number to the phone book
  strcpy(phoneBook[numContacts].name, name);
  strcpy(phoneBook[numContacts].phone, phone);

  // Increment the number of contacts
  numContacts++;
}

// Function to search for a contact in the phone book
int searchContact(char *name) {
  // Linear search through the phone book
  for (int i = 0; i < numContacts; i++) {
    if (strcmp(phoneBook[i].name, name) == 0) {
      return i;
    }
  }

  // Contact not found
  return -1;
}

// Function to delete a contact from the phone book
void deleteContact(char *name) {
  // Find the index of the contact
  int index = searchContact(name);

  // Check if the contact was found
  if (index == -1) {
    printf("Contact not found!\n");
    return;
  }

  // Shift the contacts after the deleted contact to the left
  for (int i = index; i < numContacts - 1; i++) {
    phoneBook[i] = phoneBook[i + 1];
  }

  // Decrement the number of contacts
  numContacts--;
}

// Function to print the phone book
void printPhoneBook() {
  // Print the header
  printf("Name\t\tPhone\n");
  printf("-----------------------------------------\n");

  // Print each contact
  for (int i = 0; i < numContacts; i++) {
    printf("%s\t\t%s\n", phoneBook[i].name, phoneBook[i].phone);
  }
}

// Main function
int main() {
  // Add some contacts to the phone book
  addContact("John Doe", "555-1212");
  addContact("Jane Doe", "555-1213");
  addContact("John Smith", "555-1214");

  // Print the phone book
  printPhoneBook();

  // Search for a contact
  char *name = "Jane Doe";
  int index = searchContact(name);

  if (index == -1) {
    printf("Contact not found!\n");
  } else {
    printf("Contact found: %s\n", phoneBook[index].name);
  }

  // Delete a contact
  name = "John Smith";
  deleteContact(name);

  // Print the phone book again
  printPhoneBook();

  return 0;
}