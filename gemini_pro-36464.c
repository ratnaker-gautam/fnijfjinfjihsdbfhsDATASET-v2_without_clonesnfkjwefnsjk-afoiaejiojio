//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts in the phone book
#define MAX_CONTACTS 1000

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
        printf("Phone book is full.\n");
        return;
    }

    // Copy the name and phone number into the new contact
    strcpy(phone_book[num_contacts].name, name);
    strcpy(phone_book[num_contacts].phone_number, phone_number);

    // Increment the number of contacts
    num_contacts++;
}

// Function to search for a contact in the phone book
int search_contact(char *name) {
    // Iterate over the contacts in the phone book
    for (int i = 0; i < num_contacts; i++) {
        // Check if the name matches the search term
        if (strcmp(phone_book[i].name, name) == 0) {
            // Return the index of the contact
            return i;
        }
    }

    // Return -1 if the contact was not found
    return -1;
}

// Function to print the phone book
void print_phone_book() {
    // Iterate over the contacts in the phone book
    for (int i = 0; i < num_contacts; i++) {
        // Print the name and phone number of the contact
        printf("%s: %s\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

// Main function
int main() {
    // Add some contacts to the phone book
    add_contact("Alice", "123-456-7890");
    add_contact("Bob", "123-456-7891");
    add_contact("Carol", "123-456-7892");

    // Search for a contact in the phone book
    int index = search_contact("Bob");

    // Print the phone number of the contact
    if (index != -1) {
        printf("Bob's phone number is: %s\n", phone_book[index].phone_number);
    } else {
        printf("Contact not found.\n");
    }

    // Print the phone book
    print_phone_book();

    return 0;
}