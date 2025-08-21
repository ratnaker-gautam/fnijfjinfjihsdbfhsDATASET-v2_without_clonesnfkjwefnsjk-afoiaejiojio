//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of contacts in the phone book
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct {
    char name[32];
    char phone_number[16];
    char email[64];
} Contact;

// Create an array of contacts
Contact contacts[MAX_CONTACTS];

// Initialize the number of contacts to 0
int num_contacts = 0;

// Function to add a new contact to the phone book
void add_contact(char *name, char *phone_number, char *email) {
    // Check if the phone book is full
    if (num_contacts >= MAX_CONTACTS) {
        printf("The phone book is full. Cannot add new contact.\n");
        return;
    }

    // Copy the contact information into the next available slot in the array
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone_number, phone_number);
    strcpy(contacts[num_contacts].email, email);

    // Increment the number of contacts
    num_contacts++;
}

// Function to search for a contact in the phone book by name
Contact* search_contact_by_name(char *name) {
    // Iterate over the array of contacts
    for (int i = 0; i < num_contacts; i++) {
        // Compare the name of the contact with the given name
        if (strcmp(contacts[i].name, name) == 0) {
            // Return a pointer to the contact if found
            return &contacts[i];
        }
    }

    // Return NULL if the contact is not found
    return NULL;
}

// Function to search for a contact in the phone book by phone number
Contact* search_contact_by_phone_number(char *phone_number) {
    // Iterate over the array of contacts
    for (int i = 0; i < num_contacts; i++) {
        // Compare the phone number of the contact with the given phone number
        if (strcmp(contacts[i].phone_number, phone_number) == 0) {
            // Return a pointer to the contact if found
            return &contacts[i];
        }
    }

    // Return NULL if the contact is not found
    return NULL;
}

// Function to search for a contact in the phone book by email
Contact* search_contact_by_email(char *email) {
    // Iterate over the array of contacts
    for (int i = 0; i < num_contacts; i++) {
        // Compare the email of the contact with the given email
        if (strcmp(contacts[i].email, email) == 0) {
            // Return a pointer to the contact if found
            return &contacts[i];
        }
    }

    // Return NULL if the contact is not found
    return NULL;
}

// Function to delete a contact from the phone book by name
bool delete_contact_by_name(char *name) {
    // Search for the contact in the phone book
    Contact* contact = search_contact_by_name(name);

    // Check if the contact was found
    if (contact == NULL) {
        return false;
    }

    // Shift the contacts after the deleted contact to the left
    for (int i = contact - contacts; i < num_contacts - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    // Decrement the number of contacts
    num_contacts--;

    // Return true to indicate that the contact was deleted
    return true;
}

// Function to delete a contact from the phone book by phone number
bool delete_contact_by_phone_number(char *phone_number) {
    // Search for the contact in the phone book
    Contact* contact = search_contact_by_phone_number(phone_number);

    // Check if the contact was found
    if (contact == NULL) {
        return false;
    }

    // Shift the contacts after the deleted contact to the left
    for (int i = contact - contacts; i < num_contacts - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    // Decrement the number of contacts
    num_contacts--;

    // Return true to indicate that the contact was deleted
    return true;
}

// Function to delete a contact from the phone book by email
bool delete_contact_by_email(char *email) {
    // Search for the contact in the phone book
    Contact* contact = search_contact_by_email(email);

    // Check if the contact was found
    if (contact == NULL) {
        return false;
    }

    // Shift the contacts after the deleted contact to the left
    for (int i = contact - contacts; i < num_contacts - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    // Decrement the number of contacts
    num_contacts--;

    // Return true to indicate that the contact was deleted
    return true;
}

// Function to print the phone book
void print_phone_book() {
    // Iterate over the array of contacts
    for (int i = 0; i < num_contacts; i++) {
        // Print the contact information
        printf("%s (%s, %s)\n", contacts[i].name, contacts[i].phone_number, contacts[i].email);
    }
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("John Doe", "555-1212", "john.doe@example.com");
    add_contact("Jane Smith", "555-1213", "jane.smith@example.com");
    add_contact("Bill Jones", "555-1214", "bill.jones@example.com");

    // Print the phone book
    print_phone_book();

    // Search for a contact by name
    Contact* contact = search_contact_by_name("John Doe");

    // Check if the contact was found
    if (contact != NULL) {
        // Print the contact information
        printf("Found contact:\n");
        printf("%s (%s, %s)\n", contact->name, contact->phone_number, contact->email);
    } else {
        // Print an error message
        printf("Contact not found.\n");
    }

    // Delete the contact by name
    bool deleted = delete_contact_by_name("John Doe");

    // Check if the contact was deleted
    if (deleted) {
        // Print a success message
        printf("Contact deleted.\n");
    } else {
        // Print an error message
        printf("Contact not deleted.\n");
    }

    // Print the phone book again
    print_phone_book();

    return 0;
}