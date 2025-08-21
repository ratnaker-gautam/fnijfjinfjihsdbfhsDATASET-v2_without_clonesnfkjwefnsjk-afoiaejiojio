//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

// Structure to represent a contact
typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

// Function prototypes
void addContact(Contact contacts[], int *count);
void searchContact(Contact contacts[], int count);
void displayContacts(Contact contacts[], int count);
void saveContactsToFile(Contact contacts[], int count);
void loadContactsFromFile(Contact contacts[], int *count);
void clearInputBuffer();

int main() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    int choice;

    // Load existing contacts from file
    loadContactsFromFile(contacts, &count);

    do {
        printf("\nPhone Book Menu:\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Display All Contacts\n");
        printf("4. Save Contacts to File\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer(); // Clear the input buffer for safe reading

        switch (choice) {
            case 1:
                addContact(contacts, &count);
                break;
            case 2:
                searchContact(contacts, count);
                break;
            case 3:
                displayContacts(contacts, count);
                break;
            case 4:
                saveContactsToFile(contacts, count);
                break;
            case 5:
                printf("Exiting Phone Book. Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

// Function to add a new contact
void addContact(Contact contacts[], int *count) {
    if (*count < MAX_CONTACTS) {
        printf("Enter name: ");
        fgets(contacts[*count].name, NAME_LENGTH, stdin);
        contacts[*count].name[strcspn(contacts[*count].name, "\n")] = 0; // Remove newline

        printf("Enter phone number: ");
        fgets(contacts[*count].phone, PHONE_LENGTH, stdin);
        contacts[*count].phone[strcspn(contacts[*count].phone, "\n")] = 0; // Remove newline

        (*count)++;
        printf("Contact added successfully!\n");
    } else {
        printf("Phone book is full, unable to add more contacts.\n");
    }
}

// Function to search for a contact by name
void searchContact(Contact contacts[], int count) {
    char name[NAME_LENGTH];
    printf("Enter the name to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Contact found: %s - %s\n", contacts[i].name, contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

// Function to display all contacts
void displayContacts(Contact contacts[], int count) {
    if (count == 0) {
        printf("No contacts to display.\n");
        return;
    }

    printf("\nList of Contacts:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

// Function to save contacts to a file
void saveContactsToFile(Contact contacts[], int count) {
    FILE *file = fopen("contacts.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved to 'contacts.txt'.\n");
}

// Function to load contacts from a file
void loadContactsFromFile(Contact contacts[], int *count) {
    FILE *file = fopen("contacts.txt", "r");
    if (file == NULL) {
        return; // If file doesn't exist, we just start with an empty phone book
    }

    while (fscanf(file, "%49[^,],%14[^\n]\n", contacts[*count].name, contacts[*count].phone) == 2) {
        (*count)++;
    }
    fclose(file);
}

// Function to clear input buffer
void clearInputBuffer() {
    while (getchar() != '\n'); // Clear until the end of the line
}