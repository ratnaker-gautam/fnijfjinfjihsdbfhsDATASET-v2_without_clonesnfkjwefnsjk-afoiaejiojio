//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: Donald Knuth
// A Donald Knuth-style phone book program
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define MAX_PHONE_LEN 15

// Define a structure to hold a name and phone number
struct contact {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
};

// Define an array of contacts
struct contact contacts[100];

// Function to add a new contact to the phone book
void add_contact(struct contact *new_contact) {
    // Check if the contact is already in the phone book
    for (int i = 0; i < 100; i++) {
        if (strcmp(contacts[i].name, new_contact->name) == 0) {
            printf("Contact already exists in the phone book.\n");
            return;
        }
    }
    // Add the new contact to the phone book
    for (int i = 0; i < 100; i++) {
        if (contacts[i].name[0] == '\0') {
            strcpy(contacts[i].name, new_contact->name);
            strcpy(contacts[i].phone, new_contact->phone);
            break;
        }
    }
}

// Function to search for a contact in the phone book
struct contact *search_contact(char *name) {
    // Check if the contact is in the phone book
    for (int i = 0; i < 100; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return &contacts[i];
        }
    }
    // If the contact is not in the phone book, return NULL
    return NULL;
}

// Function to print the contents of the phone book
void print_phone_book() {
    for (int i = 0; i < 100; i++) {
        if (contacts[i].name[0] != '\0') {
            printf("%s: %s\n", contacts[i].name, contacts[i].phone);
        }
    }
}

int main() {
    // Add some test data to the phone book
    struct contact new_contact1 = {"John Doe", "555-1234"};
    struct contact new_contact2 = {"Jane Doe", "555-5678"};
    add_contact(&new_contact1);
    add_contact(&new_contact2);

    // Search for a contact in the phone book
    struct contact *found_contact = search_contact("John Doe");
    if (found_contact != NULL) {
        printf("Found contact: %s: %s\n", found_contact->name, found_contact->phone);
    } else {
        printf("Contact not found.\n");
    }

    // Print the contents of the phone book
    print_phone_book();

    return 0;
}