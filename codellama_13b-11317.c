//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: optimized
// Optimized C Phone Book program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a contact
typedef struct {
    char name[50];
    char phone[20];
} Contact;

// Define the array of contacts
Contact contacts[100];

// Define the number of contacts in the array
int num_contacts = 0;

// Function to add a new contact to the phone book
void add_contact(char *name, char *phone) {
    // Check if the phone book is full
    if (num_contacts == 100) {
        printf("Phone book is full.\n");
        return;
    }

    // Add the contact to the array
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone, phone);

    // Increment the number of contacts
    num_contacts++;
}

// Function to search for a contact in the phone book
Contact *search_contact(char *name) {
    // Loop through the array of contacts
    for (int i = 0; i < num_contacts; i++) {
        // Check if the contact name matches the search query
        if (strcmp(contacts[i].name, name) == 0) {
            // Return the contact if found
            return &contacts[i];
        }
    }

    // Return NULL if the contact is not found
    return NULL;
}

// Function to print the contents of the phone book
void print_phone_book() {
    // Loop through the array of contacts
    for (int i = 0; i < num_contacts; i++) {
        // Print the contact name and phone number
        printf("%s: %s\n", contacts[i].name, contacts[i].phone);
    }
}

int main() {
    // Add some contacts to the phone book
    add_contact("Alice", "555-1234");
    add_contact("Bob", "555-5678");
    add_contact("Charlie", "555-9012");

    // Search for a contact in the phone book
    Contact *contact = search_contact("Bob");
    if (contact != NULL) {
        printf("Found contact: %s: %s\n", contact->name, contact->phone);
    } else {
        printf("Contact not found.\n");
    }

    // Print the contents of the phone book
    print_phone_book();

    return 0;
}