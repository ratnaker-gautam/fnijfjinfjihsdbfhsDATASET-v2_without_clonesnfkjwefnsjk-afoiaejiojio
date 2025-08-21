//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts in the phone book
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct Contact {
    char name[50];
    char phone_number[20];
} Contact;

// Define the phone book as an array of contacts
Contact phone_book[MAX_CONTACTS];

// Function to add a new contact to the phone book
void add_contact(char *name, char *phone_number) {
    // Find the first empty slot in the phone book
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // If there is no empty slot, print an error message
    if (i == MAX_CONTACTS) {
        printf("Phone book is full!\n");
        return;
    }

    // Copy the name and phone number into the empty slot
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to search for a contact in the phone book
void search_contact(char *name) {
    // Find the contact in the phone book
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // If the contact is not found, print an error message
    if (i == MAX_CONTACTS) {
        printf("Contact not found!\n");
        return;
    }

    // Print the contact's information
    printf("Name: %s\n", phone_book[i].name);
    printf("Phone number: %s\n", phone_book[i].phone_number);
}

// Function to delete a contact from the phone book
void delete_contact(char *name) {
    // Find the contact in the phone book
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // If the contact is not found, print an error message
    if (i == MAX_CONTACTS) {
        printf("Contact not found!\n");
        return;
    }

    // Delete the contact by setting its name and phone number to empty strings
    phone_book[i].name[0] = '\0';
    phone_book[i].phone_number[0] = '\0';
}

// Function to print the entire phone book
void print_phone_book() {
    // Print the header
    printf("Phone Book:\n");

    // Print the contacts
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] != '\0') {
            printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
        }
    }
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("John Doe", "555-123-4567");
    add_contact("Jane Doe", "555-234-5678");
    add_contact("Bill Smith", "555-345-6789");

    // Search for a contact in the phone book
    search_contact("John Doe");

    // Delete a contact from the phone book
    delete_contact("Jane Doe");

    // Print the entire phone book
    print_phone_book();

    return 0;
}