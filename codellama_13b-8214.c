//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: imaginative
// Imaginative C Phone Book Program

#include <stdio.h>
#include <string.h>

#define MAX_NAME_LEN 32
#define MAX_NUM_LEN 10
#define MAX_CONTACTS 100

// Struct to store contact information
typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUM_LEN];
} Contact;

// Function to add a new contact to the phone book
void addContact(Contact *contacts, int *numContacts) {
    // Ask for the contact's name and number
    printf("Enter the contact's name: ");
    fgets(contacts[*numContacts].name, MAX_NAME_LEN, stdin);
    printf("Enter the contact's phone number: ");
    fgets(contacts[*numContacts].number, MAX_NUM_LEN, stdin);

    // Increment the number of contacts
    (*numContacts)++;
}

// Function to search for a contact by name
Contact *searchContact(Contact *contacts, int numContacts, char *name) {
    // Iterate through the contacts and compare the names
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return &contacts[i];
        }
    }

    // If the contact is not found, return NULL
    return NULL;
}

// Function to display all contacts
void displayContacts(Contact *contacts, int numContacts) {
    // Iterate through the contacts and display the information
    for (int i = 0; i < numContacts; i++) {
        printf("%s: %s\n", contacts[i].name, contacts[i].number);
    }
}

int main() {
    // Declare an array of contacts and initialize the number of contacts to 0
    Contact contacts[MAX_CONTACTS];
    int numContacts = 0;

    // Add some sample contacts
    addContact(contacts, &numContacts);
    addContact(contacts, &numContacts);
    addContact(contacts, &numContacts);

    // Search for a contact by name
    Contact *contact = searchContact(contacts, numContacts, "John Doe");
    if (contact != NULL) {
        printf("Found contact: %s: %s\n", contact->name, contact->number);
    } else {
        printf("Contact not found.\n");
    }

    // Display all contacts
    displayContacts(contacts, numContacts);

    return 0;
}