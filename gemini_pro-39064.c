//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
    char name[50];
    char phone_number[20];
    char email[50];
} contact;

void add_contact(struct contact* contacts, int* num_contacts, char* name, char* phone_number, char* email) {
    // Check if the phone book is full
    if (*num_contacts >= MAX_CONTACTS) {
        printf("Phone book is full. Cannot add more contacts.\n");
        return;
    }

    // Add the new contact to the phone book
    strcpy(contacts[*num_contacts].name, name);
    strcpy(contacts[*num_contacts].phone_number, phone_number);
    strcpy(contacts[*num_contacts].email, email);

    // Increment the number of contacts
    (*num_contacts)++;
}

void delete_contact(struct contact* contacts, int* num_contacts, char* name) {
    // Find the index of the contact to be deleted
    int index = -1;
    for (int i = 0; i < *num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the contact was found
    if (index == -1) {
        printf("Contact not found.\n");
        return;
    }

    // Shift the contacts after the deleted contact to the left
    for (int i = index; i < *num_contacts - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    // Decrement the number of contacts
    (*num_contacts)--;
}

void print_contacts(struct contact* contacts, int num_contacts) {
    // Print the contacts in the phone book
    for (int i = 0; i < num_contacts; i++) {
        printf("Name: %s\n", contacts[i].name);
        printf("Phone number: %s\n", contacts[i].phone_number);
        printf("Email: %s\n\n", contacts[i].email);
    }
}

int main() {
    // Create an array of contacts
    contact contacts[MAX_CONTACTS];

    // Initialize the number of contacts to 0
    int num_contacts = 0;

    // Add some contacts to the phone book
    add_contact(contacts, &num_contacts, "John Doe", "555-123-4567", "john.doe@example.com");
    add_contact(contacts, &num_contacts, "Jane Doe", "555-234-5678", "jane.doe@example.com");
    add_contact(contacts, &num_contacts, "John Smith", "555-345-6789", "john.smith@example.com");

    // Print the contacts in the phone book
    print_contacts(contacts, num_contacts);

    // Delete a contact from the phone book
    delete_contact(contacts, &num_contacts, "John Doe");

    // Print the contacts in the phone book again
    print_contacts(contacts, num_contacts);

    return 0;
}