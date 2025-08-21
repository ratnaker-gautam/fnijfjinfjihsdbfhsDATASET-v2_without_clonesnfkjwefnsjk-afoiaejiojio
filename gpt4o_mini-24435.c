//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a maximum size for names and the phone book
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15
#define MAX_CONTACTS 100

// Structure to hold contact information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Contact;

// Function prototypes
void addContact(Contact *contacts, int *contactCount);
void displayContacts(Contact *contacts, int contactCount);
void searchContact(Contact *contacts, int contactCount);
void deleteContact(Contact *contacts, int *contactCount);
void saveContacts(Contact *contacts, int contactCount);
void loadContacts(Contact *contacts, int *contactCount);
void clearBuffer();

int main() {
    Contact contacts[MAX_CONTACTS];
    int contactCount = 0;
    int choice;

    // Load contacts from file if exists
    loadContacts(contacts, &contactCount);

    while (1) {
        printf("\n--- Phone Book ---\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save Contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1:
                addContact(contacts, &contactCount);
                break;
            case 2:
                displayContacts(contacts, contactCount);
                break;
            case 3:
                searchContact(contacts, contactCount);
                break;
            case 4:
                deleteContact(contacts, &contactCount);
                break;
            case 5:
                saveContacts(contacts, contactCount);
                break;
            case 6:
                saveContacts(contacts, contactCount);
                exit(0);
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    }

    return 0;
}

void addContact(Contact *contacts, int *contactCount) {
    if (*contactCount >= MAX_CONTACTS) {
        printf("Phone book is full! Cannot add more contacts.\n");
        return;
    }

    printf("Enter Name: ");
    fgets(contacts[*contactCount].name, MAX_NAME_LENGTH, stdin);
    contacts[*contactCount].name[strcspn(contacts[*contactCount].name, "\n")] = 0;

    printf("Enter Phone: ");
    fgets(contacts[*contactCount].phone, MAX_PHONE_LENGTH, stdin);
    contacts[*contactCount].phone[strcspn(contacts[*contactCount].phone, "\n")] = 0;

    (*contactCount)++;
    printf("Contact added successfully!\n");
}

void displayContacts(Contact *contacts, int contactCount) {
    if (contactCount == 0) {
        printf("No contacts available!\n");
        return;
    }

    printf("\nContacts List:\n");
    for (int i = 0; i < contactCount; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

void searchContact(Contact *contacts, int contactCount) {
    char name[MAX_NAME_LENGTH];
    printf("Enter name to search: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0;

    for (int i = 0; i < contactCount; i++) {
        if (strcasecmp(contacts[i].name, name) == 0) {
            printf("Contact found: Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void deleteContact(Contact *contacts, int *contactCount) {
    int index;
    printf("Enter contact number to delete (1 to %d): ", *contactCount);
    scanf("%d", &index);
    clearBuffer();

    if (index < 1 || index > *contactCount) {
        printf("Invalid contact number!\n");
        return;
    }

    for (int i = index - 1; i < *contactCount - 1; i++) {
        contacts[i] = contacts[i + 1];
    }
    (*contactCount)--;

    printf("Contact deleted successfully!\n");
}

void saveContacts(Contact *contacts, int contactCount) {
    FILE *file = fopen("contacts.txt", "w");
    if (file == NULL) {
        printf("Error saving contacts!\n");
        return;
    }

    for (int i = 0; i < contactCount; i++) {
        fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].phone);
    }

    fclose(file);
    printf("Contacts saved successfully!\n");
}

void loadContacts(Contact *contacts, int *contactCount) {
    FILE *file = fopen("contacts.txt", "r");
    if (file == NULL) {
        return; // No contacts to load
    }

    while (fscanf(file, "%49[^,],%14[^\n]\n", contacts[*contactCount].name, contacts[*contactCount].phone) == 2) {
        (*contactCount)++;
    }

    fclose(file);
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}