//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct {
    char name[50];
    char phone_number[20];
    char email[50];
} contact;

// Define the phone book as an array of contacts
contact phone_book[MAX_CONTACTS];

// Define the number of contacts in the phone book
int num_contacts = 0;

// Function to add a contact to the phone book
void add_contact(char *name, char *phone_number, char *email) {
    // Check if the phone book is full
    if (num_contacts >= MAX_CONTACTS) {
        printf("Phone book is full!\n");
        return;
    }

    // Copy the contact information into the phone book
    strcpy(phone_book[num_contacts].name, name);
    strcpy(phone_book[num_contacts].phone_number, phone_number);
    strcpy(phone_book[num_contacts].email, email);

    // Increment the number of contacts
    num_contacts++;
}

// Function to search for a contact in the phone book
int search_contact(char *name) {
    // Loop through the phone book
    for (int i = 0; i < num_contacts; i++) {
        // Check if the contact name matches the search term
        if (strcmp(phone_book[i].name, name) == 0) {
            // Return the index of the contact
            return i;
        }
    }

    // Return -1 if the contact was not found
    return -1;
}

// Function to print the details of a contact
void print_contact(int index) {
    // Check if the index is valid
    if (index < 0 || index >= num_contacts) {
        printf("Invalid index!\n");
        return;
    }

    // Print the contact information
    printf("Name: %s\n", phone_book[index].name);
    printf("Phone number: %s\n", phone_book[index].phone_number);
    printf("Email: %s\n", phone_book[index].email);
}

// Function to delete a contact from the phone book
void delete_contact(int index) {
    // Check if the index is valid
    if (index < 0 || index >= num_contacts) {
        printf("Invalid index!\n");
        return;
    }

    // Shift the contacts after the deleted contact to the left
    for (int i = index; i < num_contacts - 1; i++) {
        phone_book[i] = phone_book[i + 1];
    }

    // Decrement the number of contacts
    num_contacts--;
}

// Function to print the phone book
void print_phone_book() {
    // Loop through the phone book
    for (int i = 0; i < num_contacts; i++) {
        // Print the contact information
        printf("Name: %s\n", phone_book[i].name);
        printf("Phone number: %s\n", phone_book[i].phone_number);
        printf("Email: %s\n\n", phone_book[i].email);
    }
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("John Doe", "555-555-5555", "john.doe@example.com");
    add_contact("Jane Doe", "555-555-5556", "jane.doe@example.com");
    add_contact("Bob Smith", "555-555-5557", "bob.smith@example.com");

    // Print the phone book
    print_phone_book();

    // Search for a contact
    int index = search_contact("Jane Doe");

    // Print the contact details
    print_contact(index);

    // Delete the contact
    delete_contact(index);

    // Print the phone book again
    print_phone_book();

    return 0;
}