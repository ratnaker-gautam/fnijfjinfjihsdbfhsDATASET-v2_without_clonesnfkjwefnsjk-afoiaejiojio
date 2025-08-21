//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

// Declare the array of contacts
Contact contacts[MAX_CONTACTS];

// Declare the number of contacts
int num_contacts = 0;

// Function to add a contact
void add_contact(char *name, char *phone, char *email) {
    // Check if the array of contacts is full
    if (num_contacts >= MAX_CONTACTS) {
        printf("The phone book is full. Cannot add more contacts.\n");
        return;
    }

    // Copy the contact information into the array
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone, phone);
    strcpy(contacts[num_contacts].email, email);

    // Increment the number of contacts
    num_contacts++;
}

// Function to search for a contact by name
void search_contact(char *name) {
    // Linear search through the array of contacts
    for (int i = 0; i < num_contacts; i++) {
        // Compare the name of the contact with the search term
        if (strcmp(contacts[i].name, name) == 0) {
            // Print the contact information
            printf("Name: %s\n", contacts[i].name);
            printf("Phone: %s\n", contacts[i].phone);
            printf("Email: %s\n", contacts[i].email);
            return;
        }
    }

    // If the contact is not found, print an error message
    printf("Contact not found.\n");
}

// Function to delete a contact by name
void delete_contact(char *name) {
    // Linear search through the array of contacts
    for (int i = 0; i < num_contacts; i++) {
        // Compare the name of the contact with the search term
        if (strcmp(contacts[i].name, name) == 0) {
            // Shift the contacts after the deleted contact to the left
            for (int j = i + 1; j < num_contacts; j++) {
                contacts[j - 1] = contacts[j];
            }

            // Decrement the number of contacts
            num_contacts--;
            return;
        }
    }

    // If the contact is not found, print an error message
    printf("Contact not found.\n");
}

// Function to print all contacts
void print_contacts() {
    // Iterate through the array of contacts
    for (int i = 0; i < num_contacts; i++) {
        // Print the contact information
        printf("Name: %s\n", contacts[i].name);
        printf("Phone: %s\n", contacts[i].phone);
        printf("Email: %s\n\n", contacts[i].email);
    }
}

// Main function
int main() {
    // Add some example contacts to the phone book
    add_contact("John Doe", "555-123-4567", "john.doe@example.com");
    add_contact("Jane Doe", "555-234-5678", "jane.doe@example.com");
    add_contact("John Smith", "555-345-6789", "john.smith@example.com");

    // Print all contacts
    printf("Contacts:\n");
    print_contacts();

    // Search for a contact by name
    printf("\nSearching for contact: John Doe\n");
    search_contact("John Doe");

    // Delete a contact by name
    printf("\nDeleting contact: John Smith\n");
    delete_contact("John Smith");

    // Print all contacts again
    printf("\nContacts after deletion:\n");
    print_contacts();

    return 0;
}