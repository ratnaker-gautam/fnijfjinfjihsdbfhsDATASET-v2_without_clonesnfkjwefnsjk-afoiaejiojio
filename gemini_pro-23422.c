//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: cheerful
#include <stdio.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the contact struct
typedef struct contact {
  char name[50];
  char phone_number[20];
} contact;

// Define the phone book struct
typedef struct phone_book {
  contact contacts[MAX_CONTACTS];
  int num_contacts;
} phone_book;

// Create a new phone book
phone_book create_phone_book() {
  phone_book book;
  book.num_contacts = 0;
  return book;
}

// Add a contact to the phone book
void add_contact(phone_book *book, contact new_contact) {
  if (book->num_contacts < MAX_CONTACTS) {
    book->contacts[book->num_contacts] = new_contact;
    book->num_contacts++;
  } else {
    printf("Sorry, the phone book is full!\n");
  }
}

// Find a contact in the phone book by name
contact *find_contact_by_name(phone_book *book, char *name) {
  for (int i = 0; i < book->num_contacts; i++) {
    if (strcmp(book->contacts[i].name, name) == 0) {
      return &book->contacts[i];
    }
  }
  return NULL;
}

// Find a contact in the phone book by phone number
contact *find_contact_by_phone_number(phone_book *book, char *phone_number) {
  for (int i = 0; i < book->num_contacts; i++) {
    if (strcmp(book->contacts[i].phone_number, phone_number) == 0) {
      return &book->contacts[i];
    }
  }
  return NULL;
}

// Print the phone book
void print_phone_book(phone_book *book) {
  printf("Here's your phone book:\n");
  for (int i = 0; i < book->num_contacts; i++) {
    printf("%s (%s)\n", book->contacts[i].name, book->contacts[i].phone_number);
  }
}

// Main function
int main() {
  // Create a new phone book
  phone_book book = create_phone_book();

  // Add some contacts to the phone book
  contact contact1 = {"John Doe", "555-123-4567"};
  add_contact(&book, contact1);
  contact contact2 = {"Jane Doe", "555-234-5678"};
  add_contact(&book, contact2);
  contact contact3 = {"Bob Smith", "555-345-6789"};
  add_contact(&book, contact3);

  // Print the phone book
  print_phone_book(&book);

  // Find a contact by name
  contact *found_contact = find_contact_by_name(&book, "Jane Doe");
  if (found_contact != NULL) {
    printf("Found Jane Doe's contact: %s (%s)\n", found_contact->name, found_contact->phone_number);
  } else {
    printf("Sorry, I couldn't find Jane Doe's contact.\n");
  }

  // Find a contact by phone number
  found_contact = find_contact_by_phone_number(&book, "555-123-4567");
  if (found_contact != NULL) {
    printf("Found the contact with phone number 555-123-4567: %s (%s)\n", found_contact->name, found_contact->phone_number);
  } else {
    printf("Sorry, I couldn't find the contact with phone number 555-123-4567.\n");
  }

  return 0;
}