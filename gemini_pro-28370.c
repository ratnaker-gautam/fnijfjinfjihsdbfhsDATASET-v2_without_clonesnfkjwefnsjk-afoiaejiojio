//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: peaceful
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

// Create an array of contacts to store the phone book
contact phone_book[MAX_CONTACTS];

// Initialize the phone book with some sample contacts
void initialize_phone_book() {
    strcpy(phone_book[0].name, "John Doe");
    strcpy(phone_book[0].phone_number, "555-1212");
    strcpy(phone_book[1].name, "Jane Doe");
    strcpy(phone_book[1].phone_number, "555-1213");
    strcpy(phone_book[2].name, "Bob Smith");
    strcpy(phone_book[2].phone_number, "555-1214");
}

// Add a new contact to the phone book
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
        printf("The phone book is full. Cannot add new contact.\n");
        return;
    }

    // Add the new contact to the phone book
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Delete a contact from the phone book
void delete_contact(char *name) {
    // Find the contact to delete
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // If the contact was not found, print an error message
    if (i == MAX_CONTACTS) {
        printf("Contact not found. Cannot delete.\n");
        return;
    }

    // Delete the contact from the phone book
    phone_book[i].name[0] = '\0';
    phone_book[i].phone_number[0] = '\0';
}

// Print the phone book
void print_phone_book() {
    // Print the header
    printf("Phone Book:\n");
    printf("-------------------------------------\n");
    printf("| Name | Phone Number |\n");
    printf("-------------------------------------\n");

    // Print the contacts
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] != '\0') {
            printf("| %-20s | %-20s |\n", phone_book[i].name, phone_book[i].phone_number);
        }
    }

    // Print the footer
    printf("-------------------------------------\n");
}

// Main function
int main() {
    // Initialize the phone book
    initialize_phone_book();

    // Add a new contact
    add_contact("Alice Smith", "555-1215");

    // Delete a contact
    delete_contact("Bob Smith");

    // Print the phone book
    print_phone_book();

    return 0;
}