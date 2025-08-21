//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of contacts
#define MAX_CONTACTS 100

// Define the structure of a contact
typedef struct contact {
    char name[50];
    char phone[20];
    char email[50];
} contact;

// Define the phone book as an array of contacts
contact phoneBook[MAX_CONTACTS];

// Initialize the phone book with some default contacts
void initializePhoneBook() {
    strcpy(phoneBook[0].name, "John Doe");
    strcpy(phoneBook[0].phone, "555-1212");
    strcpy(phoneBook[0].email, "johndoe@example.com");

    strcpy(phoneBook[1].name, "Jane Doe");
    strcpy(phoneBook[1].phone, "555-1213");
    strcpy(phoneBook[1].email, "janedoe@example.com");
}

// Add a new contact to the phone book
void addContact() {
    // Get the contact's name, phone number, and email address
    printf("Enter the contact's name: ");
    scanf(" %s", phoneBook[0].name);

    printf("Enter the contact's phone number: ");
    scanf(" %s", phoneBook[0].phone);

    printf("Enter the contact's email address: ");
    scanf(" %s", phoneBook[0].email);

    // Add the contact to the phone book
   // phoneBook[0] = contact;
}

// Search for a contact in the phone book
void searchContact() {
    // Get the contact's name
    printf("Enter the contact's name: ");
    char name[50];
    scanf(" %s", name);

    // Search for the contact in the phone book
    int found = 0;
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            // Contact found
            printf("Contact found:\n");
            printf("Name: %s\n", phoneBook[i].name);
            printf("Phone: %s\n", phoneBook[i].phone);
            printf("Email: %s\n", phoneBook[i].email);
            found = 1;
            break;
        }
    }

    // If the contact was not found, print an error message
    if (!found) {
        printf("Contact not found.\n");
    }
}

// Delete a contact from the phone book
void deleteContact() {
    // Get the contact's name
    printf("Enter the contact's name: ");
    char name[50];
    scanf(" %s", name);

    // Search for the contact in the phone book
    int found = 0;
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            // Contact found
            // Delete the contact from the phone book
            for (int j = i; j < MAX_CONTACTS - 1; j++) {
                phoneBook[j] = phoneBook[j + 1];
            }
            found = 1;
            break;
        }
    }

    // If the contact was not found, print an error message
    if (!found) {
        printf("Contact not found.\n");
    }
}

// Print the phone book
void printPhoneBook() {
    // Print the header
    printf("Phone Book:\n");

    // Print the contacts
    for (int i = 0; i < MAX_CONTACTS; i++) {
        if (strlen(phoneBook[i].name) > 0) {
            printf("%s\n", phoneBook[i].name);
            printf("%s\n", phoneBook[i].phone);
            printf("%s\n", phoneBook[i].email);
        }
    }
}

// Main function
int main() {
    // Initialize the phone book
    initializePhoneBook();

    // Get the user's choice
    int choice;
    do {
        printf("1. Add a new contact\n");
        printf("2. Search for a contact\n");
        printf("3. Delete a contact\n");
        printf("4. Print the phone book\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                addContact();
                break;
            case 2:
                searchContact();
                break;
            case 3:
                deleteContact();
                break;
            case 4:
                printPhoneBook();
                break;
            case 5:
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}