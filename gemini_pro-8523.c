//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Define the maximum number of contacts in the phone book
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
  char name[32];
  char phone_number[16];
} contact;

// Define the structure of the phone book
typedef struct phone_book {
  contact contacts[MAX_CONTACTS];
  int num_contacts;
} phone_book;

// Define the mutex that will be used to protect the phone book
pthread_mutex_t phone_book_mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the function that will be used to add a contact to the phone book
void add_contact(phone_book *phone_book, char *name, char *phone_number) {
  // Lock the phone book
  pthread_mutex_lock(&phone_book_mutex);

  // Add the contact to the phone book
  strcpy(phone_book->contacts[phone_book->num_contacts].name, name);
  strcpy(phone_book->contacts[phone_book->num_contacts].phone_number, phone_number);
  phone_book->num_contacts++;

  // Unlock the phone book
  pthread_mutex_unlock(&phone_book_mutex);
}

// Define the function that will be used to find a contact in the phone book
contact *find_contact(phone_book *phone_book, char *name) {
  // Lock the phone book
  pthread_mutex_lock(&phone_book_mutex);

  // Find the contact in the phone book
  for (int i = 0; i < phone_book->num_contacts; i++) {
    if (strcmp(phone_book->contacts[i].name, name) == 0) {
      // Unlock the phone book
      pthread_mutex_unlock(&phone_book_mutex);

      // Return the contact
      return &phone_book->contacts[i];
    }
  }

  // Unlock the phone book
  pthread_mutex_unlock(&phone_book_mutex);

  // Return NULL if the contact was not found
  return NULL;
}

// Define the function that will be used to delete a contact from the phone book
void delete_contact(phone_book *phone_book, char *name) {
  // Lock the phone book
  pthread_mutex_lock(&phone_book_mutex);

  // Find the contact in the phone book
  for (int i = 0; i < phone_book->num_contacts; i++) {
    if (strcmp(phone_book->contacts[i].name, name) == 0) {
      // Shift the contacts down to fill the hole
      for (int j = i + 1; j < phone_book->num_contacts; j++) {
        phone_book->contacts[j - 1] = phone_book->contacts[j];
      }

      // Decrement the number of contacts
      phone_book->num_contacts--;

      // Unlock the phone book
      pthread_mutex_unlock(&phone_book_mutex);

      // Return
      return;
    }
  }

  // Unlock the phone book
  pthread_mutex_unlock(&phone_book_mutex);

  // Return if the contact was not found
  return;
}

// Define the function that will be used to print the phone book
void print_phone_book(phone_book *phone_book) {
  // Lock the phone book
  pthread_mutex_lock(&phone_book_mutex);

  // Print the phone book
  for (int i = 0; i < phone_book->num_contacts; i++) {
    printf("%s: %s\n", phone_book->contacts[i].name, phone_book->contacts[i].phone_number);
  }

  // Unlock the phone book
  pthread_mutex_unlock(&phone_book_mutex);
}

// Define the main function
int main() {
  // Create a phone book
  phone_book phone_book;

  // Initialize the phone book
  phone_book.num_contacts = 0;

  // Add some contacts to the phone book
  add_contact(&phone_book, "John Doe", "555-1212");
  add_contact(&phone_book, "Jane Doe", "555-1213");
  add_contact(&phone_book, "John Smith", "555-1214");
  add_contact(&phone_book, "Jane Smith", "555-1215");

  // Find a contact in the phone book
  contact *contact = find_contact(&phone_book, "John Doe");

  // Print the contact's phone number
  printf("%s: %s\n", contact->name, contact->phone_number);

  // Delete a contact from the phone book
  delete_contact(&phone_book, "John Doe");

  // Print the phone book
  print_phone_book(&phone_book);

  // Return 0
  return 0;
}