//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15
#define FILE_NAME "phonebook.txt"

// Structure to hold contact information
typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

// Function prototypes
void addContact();
void displayContacts();
void searchContact();
void deleteContact();
void saveContact(Contact contact);
void loadContacts(Contact contacts[], int *count);

int main() {
    int choice;

    while (1) {
        printf("\n----- Phone Book Menu -----\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("---------------------------\n");
        printf("Select an option (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact();
                break;
            case 2:
                displayContacts();
                break;
            case 3:
                searchContact();
                break;
            case 4:
                deleteContact();
                break;
            case 5:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please select again.\n");
        }
    }
    return 0;
}

void addContact() {
    Contact contact;
    printf("Enter name: ");
    scanf(" %[^\n]", contact.name);
    printf("Enter phone number: ");
    scanf(" %[^\n]", contact.phone);
    
    saveContact(contact);
    printf("Contact added successfully!\n");
}

void displayContacts() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;

    loadContacts(contacts, &count);
    
    printf("----- Contact List -----\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (%s)\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

void searchContact() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    char searchName[NAME_LENGTH];
    
    loadContacts(contacts, &count);
    
    printf("Enter name to search: ");
    scanf(" %[^\n]", searchName);
    
    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, searchName) == 0) {
            printf("Found Contact: %s (%s)\n", contacts[i].name, contacts[i].phone);
            return;
        }
    }
    printf("Contact not found!\n");
}

void deleteContact() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    char deleteName[NAME_LENGTH];
    int i, j;
    
    loadContacts(contacts, &count);
    
    printf("Enter name to delete: ");
    scanf(" %[^\n]", deleteName);
    
    for (i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, deleteName) == 0) {
            for (j = i; j < count - 1; j++) {
                contacts[j] = contacts[j + 1]; // Shift contacts left
            }
            count--; // Reduce contact count
            printf("Contact deleted successfully!\n");
            break;
        }
    }
    
    // Save the updated contact list
    FILE *file = fopen(FILE_NAME, "w");
    for (i = 0; i < count; i++) {
        fprintf(file, "%s;%s\n", contacts[i].name, contacts[i].phone);
    }
    fclose(file);
}

void saveContact(Contact contact) {
    FILE *file = fopen(FILE_NAME, "a");
    if (file != NULL) {
        fprintf(file, "%s;%s\n", contact.name, contact.phone);
        fclose(file);
    } else {
        printf("Unable to open file for saving contacts.\n");
    }
}

void loadContacts(Contact contacts[], int *count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        *count = 0; // No contacts yet.
        return;
    }

    *count = 0;
    while (fscanf(file, " %49[^;];%14[^\n]", contacts[*count].name, contacts[*count].phone) == 2) {
        (*count)++;
    }
    fclose(file);
}