//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 100

// Structure to store contact information
struct contact {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

// Function to initialize the phone book
void init_phone_book(struct contact *phone_book, int max_entries) {
    int i;

    for (i = 0; i < max_entries; i++) {
        phone_book[i].name[0] = '\0';
        phone_book[i].phone_number[0] = '\0';
    }
}

// Function to add a new contact to the phone book
void add_contact(struct contact *phone_book, char *name, char *phone_number) {
    int i;

    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strlen(phone_book[i].name) < MAX_NAME_LENGTH &&
                strlen(phone_book[i].phone_number) < MAX_PHONE_NUMBER_LENGTH) {
            break;
        }
    }

    if (i == MAX_ENTRIES) {
        printf("Phone book is full, cannot add any more contacts.\n");
        return;
    }

    strcpy(phone_book[i].name, name);
    strcpy(phone_book[i].phone_number, phone_number);
}

// Function to search for a contact in the phone book
struct contact *search_contact(struct contact *phone_book, char *name) {
    int i;

    for (i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return &phone_book[i];
        }
    }

    return NULL;
}

// Function to remove a contact from the phone book
void remove_contact(struct contact *phone_book, int index) {
    if (index < 0 || index >= MAX_ENTRIES) {
        printf("Invalid index %d, cannot remove any contacts.\n", index);
        return;
    }

    strcpy(phone_book[index].name, "");
    strcpy(phone_book[index].phone_number, "");
}

int main() {
    struct contact phone_book[MAX_ENTRIES];
    int i;

    // Initialize the phone book
    init_phone_book(phone_book, MAX_ENTRIES);

    // Add some contacts to the phone book
    add_contact(phone_book, "John Doe", "555-1234");
    add_contact(phone_book, "Jane Doe", "555-5678");
    add_contact(phone_book, "Bob Smith", "555-9012");

    // Search for a contact in the phone book
    struct contact *contact = search_contact(phone_book, "Jane Doe");
    if (contact != NULL) {
        printf("Found contact %s with phone number %s.\n", contact->name, contact->phone_number);
    } else {
        printf("No contact found with name %s.\n", "Jane Doe");
    }

    // Remove a contact from the phone book
    remove_contact(phone_book, 1);

    return 0;
}