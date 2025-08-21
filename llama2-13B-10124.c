//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_PHONE_NUMBER_LENGTH 20

// Structure to store contact information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} contact_t;

// Function to print a contact's information
void print_contact(contact_t *contact);

// Function to add a contact to the phone book
void add_contact(contact_t *phone_book, char *name, char *phone_number);

// Function to search for a contact in the phone book
contact_t *search_contact(contact_t *phone_book, char *name);

// Function to remove a contact from the phone book
void remove_contact(contact_t *phone_book, char *name);

// Global phone book array
contact_t phone_book[100];

int main() {
    // Initialize the phone book
    for (int i = 0; i < 100; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }

    // Add some contacts
    add_contact(phone_book, "Alice", "555-1234");
    add_contact(phone_book, "Bob", "555-5678");
    add_contact(phone_book, "Charlie", "555-9012");

    // Search for a contact
    contact_t *found_contact = search_contact(phone_book, "Alice");
    if (found_contact != NULL) {
        printf("Found contact: %s %s\n", found_contact->name, found_contact->phone_number);
    } else {
        printf("Contact not found\n");
    }

    // Remove a contact
    remove_contact(phone_book, "Bob");

    // Print the phone book
    for (int i = 0; i < 100; i++) {
        print_contact(&phone_book[i]);
    }

    return 0;
}

// Function to print a contact's information
void print_contact(contact_t *contact) {
    printf("%s %s\n", contact->name, contact->phone_number);
}

// Function to add a contact to the phone book
void add_contact(contact_t *phone_book, char *name, char *phone_number) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Contact already exists, update the phone number
            strcpy(phone_book[i].phone_number, phone_number);
            return;
        }
    }
    // Contact does not exist, add it to the end of the list
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
    i++;
}

// Function to search for a contact in the phone book
contact_t *search_contact(contact_t *phone_book, char *name) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

// Function to remove a contact from the phone book
void remove_contact(contact_t *phone_book, char *name) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Found the contact, remove it from the list
            memmove(phone_book + i, phone_book + i + 1, (100 - i - 1) * sizeof(contact_t));
            break;
        }
    }
}