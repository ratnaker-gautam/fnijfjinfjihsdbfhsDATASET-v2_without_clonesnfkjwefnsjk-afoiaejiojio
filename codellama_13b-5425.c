//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the size of the phone book
#define PHONE_BOOK_SIZE 100

// Define the structure for a contact
typedef struct {
  char name[50];
  char phone[15];
} Contact;

// Define the structure for the phone book
typedef struct {
  Contact contacts[PHONE_BOOK_SIZE];
  int size;
} PhoneBook;

// Function to add a contact to the phone book
void addContact(PhoneBook *phoneBook, const char *name, const char *phone) {
  if (phoneBook->size < PHONE_BOOK_SIZE) {
    strcpy(phoneBook->contacts[phoneBook->size].name, name);
    strcpy(phoneBook->contacts[phoneBook->size].phone, phone);
    phoneBook->size++;
  }
}

// Function to find a contact in the phone book
int findContact(PhoneBook *phoneBook, const char *name) {
  for (int i = 0; i < phoneBook->size; i++) {
    if (strcmp(phoneBook->contacts[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// Function to print the phone book
void printPhoneBook(PhoneBook *phoneBook) {
  printf("Phone Book:\n");
  for (int i = 0; i < phoneBook->size; i++) {
    printf("  %s: %s\n", phoneBook->contacts[i].name, phoneBook->contacts[i].phone);
  }
}

int main() {
  PhoneBook phoneBook;
  phoneBook.size = 0;

  // Add some contacts to the phone book
  addContact(&phoneBook, "John Doe", "555-1234");
  addContact(&phoneBook, "Jane Doe", "555-5678");
  addContact(&phoneBook, "Bob Smith", "555-9012");

  // Find a contact in the phone book
  int index = findContact(&phoneBook, "Jane Doe");
  if (index >= 0) {
    printf("Found contact at index %d\n", index);
  } else {
    printf("Contact not found\n");
  }

  // Print the phone book
  printPhoneBook(&phoneBook);

  return 0;
}