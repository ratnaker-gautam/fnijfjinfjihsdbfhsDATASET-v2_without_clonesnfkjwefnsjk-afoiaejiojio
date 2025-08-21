//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts that can be stored in the phone book
#define MAX_CONTACTS 1000

// Define the structure for a contact in the phone book
typedef struct {
    char name[50];
    char phone_number[20];
} Contact;

// Function to add a new contact to the phone book
void add_contact(Contact* phone_book, int num_contacts, char* name, char* phone_number) {
    if (num_contacts >= MAX_CONTACTS) {
        printf("Error: Phone book is full.\n");
        return;
    }

    // Find the next empty slot in the phone book
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (phone_book[i].name[0] == '\0') {
            break;
        }
    }

    // Copy the contact information to the empty slot
    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);

    // Increment the number of contacts in the phone book
    num_contacts++;
}

// Function to search for a contact in the phone book by name
int search_contact_by_name(Contact* phone_book, int num_contacts, char* name) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for a contact in the phone book by phone number
int search_contact_by_phone_number(Contact* phone_book, int num_contacts, char* phone_number) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].phone_number, phone_number) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print all contacts in the phone book
void print_contacts(Contact* phone_book, int num_contacts) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (phone_book[i].name[0]!= '\0') {
            printf("%s - %s\n", phone_book[i].name, phone_book[i].phone_number);
        }
    }
}

// Main function
int main() {
    Contact phone_book[MAX_CONTACTS];
    int num_contacts = 0;

    // Initialize the phone book with some contacts
    add_contact(phone_book, num_contacts, "John Doe", "555-1234");
    add_contact(phone_book, num_contacts, "Jane Smith", "555-5678");

    // Print the initial phone book
    printf("Initial phone book:\n");
    print_contacts(phone_book, num_contacts);

    // Search for a contact by name
    int index = search_contact_by_name(phone_book, num_contacts, "John Doe");
    if (index!= -1) {
        printf("Found John Doe at index %d\n", index);
    } else {
        printf("John Doe not found.\n");
    }

    // Search for a contact by phone number
    index = search_contact_by_phone_number(phone_book, num_contacts, "555-1234");
    if (index!= -1) {
        printf("Found contact at index %d with phone number %s\n", index, phone_book[index].phone_number);
    } else {
        printf("Contact with phone number 555-1234 not found.\n");
    }

    // Add a new contact
    add_contact(phone_book, num_contacts, "Bob Johnson", "555-9876");

    // Print the updated phone book
    printf("Updated phone book:\n");
    print_contacts(phone_book, num_contacts);

    return 0;
}