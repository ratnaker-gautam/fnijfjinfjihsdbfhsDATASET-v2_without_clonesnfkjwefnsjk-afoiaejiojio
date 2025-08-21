//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LEN 100
#define MAX_PHONE_LEN 15

// Structure to hold a contact's information
typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} Contact;

// Function prototypes
void displayMenu();
void addContact(Contact contacts[], int *count);
void viewContacts(Contact contacts[], int count);
void searchContact(Contact contacts[], int count);
void deleteContact(Contact contacts[], int *count);
void loadContacts(Contact contacts[], int *count);
void saveContacts(Contact contacts[], int count);

int main() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    int choice;

    // Load contacts from file at the start
    loadContacts(contacts, &count);

    while (1) {
        displayMenu();
        printf("Please select an option: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline character

        switch (choice) {
            case 1:
                addContact(contacts, &count);
                break;
            case 2:
                viewContacts(contacts, count);
                break;
            case 3:
                searchContact(contacts, count);
                break;
            case 4:
                deleteContact(contacts, &count);
                break;
            case 5:
                saveContacts(contacts, count);
                printf("Contacts saved successfully!\n");
                break;
            case 6:
                printf("Exiting the phone book. Goodbye!\n");
                saveContacts(contacts, count); // Save before exiting
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n=== Phone Book Menu ===\n");
    printf("1. Add Contact\n");
    printf("2. View Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Exit\n");
}

void addContact(Contact contacts[], int *count) {
    if (*count >= MAX_CONTACTS) {
        printf("Contact list full. Cannot add more contacts.\n");
        return;
    }

    printf("Enter name: ");
    fgets(contacts[*count].name, MAX_NAME_LEN, stdin);
    contacts[*count].name[strcspn(contacts[*count].name, "\n")] = 0; // Remove newline

    printf("Enter phone number: ");
    fgets(contacts[*count].phone, MAX_PHONE_LEN, stdin);
    contacts[*count].phone[strcspn(contacts[*count].phone, "\n")] = 0; // Remove newline

    (*count)++;
    printf("Contact added successfully!\n");
}

void viewContacts(Contact contacts[], int count) {
    if (count == 0) {
        printf("No contacts available.\n");
        return;
    }
    
    printf("\n=== Contact List ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

void searchContact(Contact contacts[], int count) {
    char query[MAX_NAME_LEN];
    printf("Enter name to search: ");
    fgets(query, MAX_NAME_LEN, stdin);
    query[strcspn(query, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, query) == 0) {
            printf("Contact found: Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Contact not found.\n");
    }
}

void deleteContact(Contact contacts[], int *count) {
    char query[MAX_NAME_LEN];
    printf("Enter name to delete: ");
    fgets(query, MAX_NAME_LEN, stdin);
    query[strcspn(query, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < *count; i++) {
        if (strcmp(contacts[i].name, query) == 0) {
            found = 1;
            for (int j = i; j < *count - 1; j++) {
                contacts[j] = contacts[j + 1]; // Move the later contacts up
            }
            (*count)--;
            printf("Contact deleted successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("Contact not found.\n");
    }
}

void loadContacts(Contact contacts[], int *count) {
    FILE *file = fopen("contacts.txt", "r");
    if (file) {
        while (fscanf(file, "%99[^\n]\n%14[^\n]\n", contacts[*count].name, contacts[*count].phone) != EOF) {
            (*count)++;
        }
        fclose(file);
    }
}

void saveContacts(Contact contacts[], int count) {
    FILE *file = fopen("contacts.txt", "w");
    if (file) {
        for (int i = 0; i < count; i++) {
            fprintf(file, "%s\n%s\n", contacts[i].name, contacts[i].phone);
        }
        fclose(file);
    } else {
        printf("Error saving contacts!\n");
    }
}