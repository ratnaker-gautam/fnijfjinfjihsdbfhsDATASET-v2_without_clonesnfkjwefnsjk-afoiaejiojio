//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char number[20];
} Contact;

Contact contacts[MAX_CONTACTS];
int numContacts = 0;

void addContact(Contact contact) {
    contacts[numContacts++] = contact;
}

void printContacts() {
    for (int i = 0; i < numContacts; i++) {
        printf("%s: %s\n", contacts[i].name, contacts[i].number);
    }
}

void searchContact(char *name) {
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("%s: %s\n", contacts[i].name, contacts[i].number);
        }
    }
}

void deleteContact(char *name) {
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            for (int j = i; j < numContacts - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            numContacts--;
            break;
        }
    }
}

int main() {
    // Initialize the phone book
    numContacts = 0;

    // Add some contacts
    addContact((Contact) {"John Doe", "555-1212"});
    addContact((Contact) {"Jane Doe", "555-1213"});
    addContact((Contact) {"Bill Smith", "555-1214"});

    // Print the contacts
    printContacts();

    // Search for a contact
    searchContact("John Doe");

    // Delete a contact
    deleteContact("Bill Smith");

    // Print the contacts again
    printContacts();

    return 0;
}