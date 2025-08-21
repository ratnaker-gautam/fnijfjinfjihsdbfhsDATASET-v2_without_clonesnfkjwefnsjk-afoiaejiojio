//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: careful
/*
 * Phone Book Example Program
 *
 * This program demonstrates a simple phone book application
 * that allows users to add, search, and delete contact information
 * for people in their contact list.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LEN 32
#define MAX_PHONE_LEN 16

// Contact structure
struct contact {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
};

// Phone book structure
struct phone_book {
    struct contact contacts[MAX_CONTACTS];
    int num_contacts;
};

// Function prototypes
void add_contact(struct phone_book *phone_book, const char *name, const char *phone);
void search_contact(struct phone_book *phone_book, const char *name);
void delete_contact(struct phone_book *phone_book, const char *name);

int main(void) {
    // Create a new phone book
    struct phone_book phone_book;
    phone_book.num_contacts = 0;

    // Add some sample contacts
    add_contact(&phone_book, "John", "555-1234");
    add_contact(&phone_book, "Jane", "555-5678");
    add_contact(&phone_book, "Bob", "555-9012");

    // Search for a contact
    search_contact(&phone_book, "Jane");

    // Delete a contact
    delete_contact(&phone_book, "John");

    return 0;
}

// Function definitions
void add_contact(struct phone_book *phone_book, const char *name, const char *phone) {
    if (phone_book->num_contacts >= MAX_CONTACTS) {
        printf("Phone book is full, unable to add new contact.\n");
        return;
    }

    // Add the new contact to the phone book
    strcpy(phone_book->contacts[phone_book->num_contacts].name, name);
    strcpy(phone_book->contacts[phone_book->num_contacts].phone, phone);
    phone_book->num_contacts++;

    printf("Contact added successfully.\n");
}

void search_contact(struct phone_book *phone_book, const char *name) {
    // Search for the contact in the phone book
    for (int i = 0; i < phone_book->num_contacts; i++) {
        if (strcmp(phone_book->contacts[i].name, name) == 0) {
            printf("Found contact: %s (%s)\n", name, phone_book->contacts[i].phone);
            return;
        }
    }

    // If the contact was not found, print an error message
    printf("Contact not found.\n");
}

void delete_contact(struct phone_book *phone_book, const char *name) {
    // Search for the contact in the phone book
    for (int i = 0; i < phone_book->num_contacts; i++) {
        if (strcmp(phone_book->contacts[i].name, name) == 0) {
            // Remove the contact from the phone book
            for (int j = i; j < phone_book->num_contacts - 1; j++) {
                phone_book->contacts[j] = phone_book->contacts[j + 1];
            }
            phone_book->num_contacts--;

            printf("Contact deleted successfully.\n");
            return;
        }
    }

    // If the contact was not found, print an error message
    printf("Contact not found.\n");
}