//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 32
#define MAX_PHONE_NUMBER_LENGTH 16
#define MAX_NUMBER_OF_CONTACTS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} Contact;

Contact contacts[MAX_NUMBER_OF_CONTACTS];
int numberOfContacts = 0;

void addContact(char *name, char *phoneNumber) {
    if (numberOfContacts >= MAX_NUMBER_OF_CONTACTS) {
        printf("The phone book is full. Cannot add any more contacts.\n");
    } else {
        strcpy(contacts[numberOfContacts].name, name);
        strcpy(contacts[numberOfContacts].phoneNumber, phoneNumber);
        numberOfContacts++;
    }
}

void deleteContact(char *name) {
    int i;

    for (i = 0; i < numberOfContacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            // Shift the remaining contacts down one position
            for (int j = i; j < numberOfContacts - 1; j++) {
                strcpy(contacts[j].name, contacts[j + 1].name);
                strcpy(contacts[j].phoneNumber, contacts[j + 1].phoneNumber);
            }

            // Decrement the number of contacts
            numberOfContacts--;

            // Break out of the loop since the contact has been found and deleted
            break;
        }
    }
}

void searchForContact(char *name) {
    int i;

    for (i = 0; i < numberOfContacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Contact found: %s, %s\n", contacts[i].name, contacts[i].phoneNumber);
            return;
        }
    }

    printf("Contact not found.\n");
}

void printAllContacts() {
    int i;

    for (i = 0; i < numberOfContacts; i++) {
        printf("%s, %s\n", contacts[i].name, contacts[i].phoneNumber);
    }
}

int main() {
    // Add some contacts to the phone book
    addContact("Alice", "555-1212");
    addContact("Bob", "555-1213");
    addContact("Carol", "555-1214");
    addContact("Dave", "555-1215");
    addContact("Eve", "555-1216");

    // Delete a contact from the phone book
    deleteContact("Bob");

    // Search for a contact in the phone book
    searchForContact("Carol");

    // Print all contacts in the phone book
    printAllContacts();

    return 0;
}