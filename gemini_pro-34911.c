//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the contact information
typedef struct Contact {
    char name[50];
    char number[15];
    char email[50];
} Contact;

// Function to add a new contact
void addContact(Contact *contacts, int *numContacts) {
    // Get the name, number, and email from the user
    printf("Enter the name: ");
    scanf("%s", contacts[*numContacts].name);
    printf("Enter the number: ");
    scanf("%s", contacts[*numContacts].number);
    printf("Enter the email: ");
    scanf("%s", contacts[*numContacts].email);

    // Increment the number of contacts
    (*numContacts)++;
}

// Function to search for a contact
int searchContact(Contact *contacts, int numContacts, char *name) {
    // Iterate over the contacts and compare the names
    for (int i = 0; i < numContacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            // Return the index of the contact
            return i;
        }
    }

    // Return -1 if the contact is not found
    return -1;
}

// Function to print the contact information
void printContact(Contact contact) {
    printf("Name: %s\n", contact.name);
    printf("Number: %s\n", contact.number);
    printf("Email: %s\n", contact.email);
}

// Function to print all the contacts
void printAllContacts(Contact *contacts, int numContacts) {
    // Iterate over the contacts and print the information
    for (int i = 0; i < numContacts; i++) {
        printContact(contacts[i]);
        printf("\n");
    }
}

// Function to delete a contact
void deleteContact(Contact *contacts, int *numContacts, int index) {
    // Shift the contacts after the deleted contact to the left
    for (int i = index; i < *numContacts - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    // Decrement the number of contacts
    (*numContacts)--;
}

// Main function
int main() {
    // Create an array of contacts
    Contact contacts[100];

    // Initialize the number of contacts to 0
    int numContacts = 0;

    // Loop to get the user's choice
    int choice;
    do {
        // Print the menu
        printf("1. Add a contact\n");
        printf("2. Search for a contact\n");
        printf("3. Print all contacts\n");
        printf("4. Delete a contact\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                addContact(contacts, &numContacts);
                break;
            case 2:
                // Get the name to search for
                char name[50];
                printf("Enter the name to search for: ");
                scanf("%s", name);

                // Search for the contact
                int index = searchContact(contacts, numContacts, name);

                // Print the contact information if found
                if (index != -1) {
                    printContact(contacts[index]);
                } else {
                    printf("Contact not found.\n");
                }
                break;
            case 3:
                printAllContacts(contacts, numContacts);
                break;
            case 4:
                // Get the name of the contact to delete
                printf("Enter the name of the contact to delete: ");
                scanf("%s", name);

                // Search for the contact
                index = searchContact(contacts, numContacts, name);

                // Delete the contact if found
                if (index != -1) {
                    deleteContact(contacts, &numContacts, index);
                    printf("Contact deleted.\n");
                } else {
                    printf("Contact not found.\n");
                }
                break;
            case 5:
                // Quit the program
                break;
            default:
                // Invalid choice
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    } while (choice != 5);

    return 0;
}