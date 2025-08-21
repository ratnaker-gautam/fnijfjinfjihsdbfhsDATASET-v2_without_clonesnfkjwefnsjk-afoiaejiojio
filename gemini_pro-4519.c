//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts in the phone book
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
    char name[50];
    char phone_number[20];
} contact;

// Define the phone book as an array of contacts
contact phone_book[MAX_CONTACTS];

// Define the number of contacts in the phone book
int num_contacts = 0;

// Function to add a new contact to the phone book
void add_contact(char *name, char *phone_number) {
    // Check if the phone book is full
    if (num_contacts >= MAX_CONTACTS) {
        printf("Error: The phone book is full.\n");
        return;
    }

    // Copy the name and phone number into the new contact
    strcpy(phone_book[num_contacts].name, name);
    strcpy(phone_book[num_contacts].phone_number, phone_number);

    // Increment the number of contacts
    num_contacts++;
}

// Function to search a contact in the phone book by name
contact *search_contact_by_name(char *name) {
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

// Function to delete a contact from the phone book by name
void delete_contact_by_name(char *name) {
    // Find the contact in the phone book
    contact *contact = search_contact_by_name(name);

    // Check if the contact was found
    if (contact == NULL) {
        printf("Error: The contact was not found.\n");
        return;
    }

    // Shift the contacts after the deleted contact to the left
    for (int i = contact - phone_book; i < num_contacts - 1; i++) {
        phone_book[i] = phone_book[i + 1];
    }

    // Decrement the number of contacts
    num_contacts--;
}

// Function to print the phone book
void print_phone_book() {
    // Iterate over the contacts in the phone book
    for (int i = 0; i < num_contacts; i++) {
        // Print the contact's name and phone number
        printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("John Doe", "123-456-7890");
    add_contact("Jane Doe", "987-654-3210");
    add_contact("Michael Smith", "111-222-3333");

    // Print the phone book
    print_phone_book();

    // Search for a contact in the phone book
    contact *contact = search_contact_by_name("John Doe");

    // Print the contact's phone number
    printf("John Doe's phone number is: %s\n", contact->phone_number);

    // Delete a contact from the phone book
    delete_contact_by_name("Michael Smith");

    // Print the phone book
    print_phone_book();

    return 0;
}