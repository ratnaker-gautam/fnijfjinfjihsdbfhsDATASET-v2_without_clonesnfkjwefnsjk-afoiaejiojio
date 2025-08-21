//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: decentralized
// Decentralized Phone Book Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for storing contact information
typedef struct {
    char name[50];
    char phone[20];
} Contact;

// Function for adding a new contact to the phone book
void addContact(Contact *contacts, int *numContacts, char *name, char *phone) {
    // Check if the phone book is full
    if (*numContacts == 100) {
        printf("Phone book is full.\n");
        return;
    }

    // Add the new contact to the phone book
    strcpy(contacts[*numContacts].name, name);
    strcpy(contacts[*numContacts].phone, phone);
    *numContacts += 1;
}

// Function for searching for a contact in the phone book
int searchContact(Contact *contacts, int numContacts, char *name) {
    // Search for the contact in the phone book
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return i;
        }
    }

    // If the contact is not found, return -1
    return -1;
}

// Function for printing the phone book
void printPhoneBook(Contact *contacts, int numContacts) {
    // Print the phone book
    for (int i = 0; i < numContacts; i++) {
        printf("%s: %s\n", contacts[i].name, contacts[i].phone);
    }
}

// Main function
int main() {
    // Initialize the phone book
    Contact contacts[100];
    int numContacts = 0;

    // Add some contacts to the phone book
    addContact(contacts, &numContacts, "Alice", "555-1234");
    addContact(contacts, &numContacts, "Bob", "555-5678");
    addContact(contacts, &numContacts, "Charlie", "555-9012");

    // Search for a contact in the phone book
    int index = searchContact(contacts, numContacts, "Bob");
    if (index != -1) {
        printf("Bob's phone number is %s\n", contacts[index].phone);
    } else {
        printf("Bob is not in the phone book\n");
    }

    // Print the phone book
    printPhoneBook(contacts, numContacts);

    return 0;
}