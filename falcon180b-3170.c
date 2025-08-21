//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts that can be stored in the phone book
#define MAX_CONTACTS 1000

// Define the structure of a contact
typedef struct {
    char name[100];
    int phone_number;
} contact_t;

// Function to add a contact to the phone book
void add_contact(contact_t* phone_book, int index, char* name, int phone_number) {
    // Check if the phone book is full
    if (index >= MAX_CONTACTS) {
        printf("Phone book is full. Cannot add more contacts.\n");
        return;
    }

    // Add the contact to the phone book
    strcpy(phone_book[index].name, name);
    phone_book[index].phone_number = phone_number;
}

// Function to search for a contact in the phone book
int search_contact(contact_t* phone_book, int size, char* name) {
    // Loop through the phone book and search for the contact
    for (int i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            // Contact found
            return i;
        }
    }

    // Contact not found
    return -1;
}

// Function to print the contents of the phone book
void print_phone_book(contact_t* phone_book, int size) {
    // Loop through the phone book and print the contacts
    for (int i = 0; i < size; i++) {
        printf("%s - %d\n", phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    // Initialize the phone book with empty contacts
    contact_t phone_book[MAX_CONTACTS];
    memset(phone_book, 0, sizeof(phone_book));

    // Add some contacts to the phone book
    add_contact(phone_book, 0, "John Doe", 1234567890);
    add_contact(phone_book, 1, "Jane Smith", 9876543210);

    // Print the contents of the phone book
    printf("Phone book:\n");
    print_phone_book(phone_book, 2);

    // Search for a contact in the phone book
    int index = search_contact(phone_book, 2, "Jane Smith");
    if (index!= -1) {
        printf("Found contact at index %d\n", index);
    } else {
        printf("Contact not found\n");
    }

    return 0;
}