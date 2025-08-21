//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts in the phone book
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
    char name[50];
    char number[20];
} contact;

// Define the phone book as an array of contacts
contact phone_book[MAX_CONTACTS];

// Initialize the phone book with some sample data
void initialize_phone_book() {
    strcpy(phone_book[0].name, "Ada Lovelace");
    strcpy(phone_book[0].number, "123-456-7890");
    strcpy(phone_book[1].name, "Charles Babbage");
    strcpy(phone_book[1].number, "234-567-8901");
    strcpy(phone_book[2].name, "Grace Hopper");
    strcpy(phone_book[2].number, "345-678-9012");
}

// Add a new contact to the phone book
void add_contact(char *name, char *number) {
    // Find the first empty slot in the phone book
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // If there is no empty slot, the phone book is full
    if (i == MAX_CONTACTS) {
        printf("The phone book is full.\n");
        return;
    }

    // Copy the new contact's information into the phone book
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].number, number);

    // Print a message to the user
    printf("Contact added successfully.\n");
}

// Delete a contact from the phone book
void delete_contact(char *name) {
    // Find the contact to be deleted
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // If the contact was not found, print a message to the user
    if (i == MAX_CONTACTS) {
        printf("Contact not found.\n");
        return;
    }

    // Delete the contact's information from the phone book
    phone_book[i].name[0] = '\0';
    phone_book[i].number[0] = '\0';

    // Print a message to the user
    printf("Contact deleted successfully.\n");
}

// Search for a contact in the phone book
void search_contact(char *name) {
    // Find the contact to be searched for
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }

    // If the contact was not found, print a message to the user
    if (i == MAX_CONTACTS) {
        printf("Contact not found.\n");
        return;
    }

    // Print the contact's information to the user
    printf("Name: %s\n", phone_book[i].name);
    printf("Number: %s\n", phone_book[i].number);
}

// Print the entire phone book
void print_phone_book() {
    int i;
    for (i = 0; i < MAX_CONTACTS; i++) {
        if (phone_book[i].name[0] != '\0') {
            printf("%s: %s\n", phone_book[i].name, phone_book[i].number);
        }
    }
}

// Main function
int main() {
    // Initialize the phone book
    initialize_phone_book();

    // Print the phone book
    print_phone_book();

    // Add a new contact
    add_contact("Alan Turing", "456-789-0123");

    // Print the phone book
    print_phone_book();

    // Delete a contact
    delete_contact("Charles Babbage");

    // Print the phone book
    print_phone_book();

    // Search for a contact
    search_contact("Grace Hopper");

    return 0;
}