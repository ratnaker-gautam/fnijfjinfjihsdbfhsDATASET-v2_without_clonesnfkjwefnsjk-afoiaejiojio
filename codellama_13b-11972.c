//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: systematic
/*
 * C Phone Book Example Program
 *
 * This program allows the user to add, remove, and search for contacts in a phone book.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the size of the phone book
#define PHONE_BOOK_SIZE 100

// Define the structure for a contact
typedef struct {
    char name[50];
    char phone_number[20];
} Contact;

// Define the structure for the phone book
typedef struct {
    Contact contacts[PHONE_BOOK_SIZE];
    int num_contacts;
} PhoneBook;

// Function to add a contact to the phone book
void add_contact(PhoneBook *phone_book, Contact contact) {
    phone_book->contacts[phone_book->num_contacts] = contact;
    phone_book->num_contacts++;
}

// Function to remove a contact from the phone book
void remove_contact(PhoneBook *phone_book, char *name) {
    int index = 0;
    for (int i = 0; i < phone_book->num_contacts; i++) {
        if (strcmp(phone_book->contacts[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    for (int i = index; i < phone_book->num_contacts - 1; i++) {
        phone_book->contacts[i] = phone_book->contacts[i + 1];
    }
    phone_book->num_contacts--;
}

// Function to search for a contact in the phone book
int search_contact(PhoneBook *phone_book, char *name) {
    for (int i = 0; i < phone_book->num_contacts; i++) {
        if (strcmp(phone_book->contacts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Main function
int main() {
    PhoneBook phone_book;
    phone_book.num_contacts = 0;

    // Add contacts to the phone book
    Contact contact1;
    strcpy(contact1.name, "John Doe");
    strcpy(contact1.phone_number, "123-456-7890");
    add_contact(&phone_book, contact1);

    Contact contact2;
    strcpy(contact2.name, "Jane Doe");
    strcpy(contact2.phone_number, "987-654-3210");
    add_contact(&phone_book, contact2);

    // Remove a contact from the phone book
    remove_contact(&phone_book, "John Doe");

    // Search for a contact in the phone book
    int index = search_contact(&phone_book, "Jane Doe");
    if (index != -1) {
        printf("Contact found at index %d\n", index);
    } else {
        printf("Contact not found\n");
    }

    return 0;
}