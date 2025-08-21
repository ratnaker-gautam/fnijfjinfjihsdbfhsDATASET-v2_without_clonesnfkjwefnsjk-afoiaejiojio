//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 15
#define MAX_NUM_CONTACTS 100

// Struct to hold each contact's information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
} Contact;

// Function to add a new contact to the phone book
void addContact(Contact* phonebook, int numContacts, char* name, char* phoneNumber) {
    if (numContacts >= MAX_NUM_CONTACTS) {
        printf("Phone book is full! ");
        return;
    }

    // Copy the name and phone number into the phone book
    strcpy(phonebook[numContacts].name, name);
    strcpy(phonebook[numContacts].phoneNumber, phoneNumber);

    // Increment the number of contacts
    numContacts++;
}

// Function to search for a contact in the phone book
Contact* searchContact(Contact* phonebook, int numContacts, char* name) {
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            return &phonebook[i];
        }
    }
    return NULL;
}

// Function to print all contacts in the phone book
void printPhonebook(Contact* phonebook, int numContacts) {
    printf("Phone Book:\n");
    for (int i = 0; i < numContacts; i++) {
        printf("%s: %s\n", phonebook[i].name, phonebook[i].phoneNumber);
    }
}

// Main function
int main() {
    Contact phonebook[MAX_NUM_CONTACTS];
    int numContacts = 0;

    // Add some sample contacts
    addContact(phonebook, numContacts, "John Doe", "555-1234");
    addContact(phonebook, numContacts, "Jane Doe", "555-5678");

    // Print the phone book
    printPhonebook(phonebook, numContacts);

    // Search for a contact
    Contact* contact = searchContact(phonebook, numContacts, "John Doe");
    if (contact!= NULL) {
        printf("Found contact: %s - %s\n", contact->name, contact->phoneNumber);
    } else {
        printf("Contact not found.\n");
    }

    return 0;
}