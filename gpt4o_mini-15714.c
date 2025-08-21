//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15
#define FILE_NAME "phonebook.txt"

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

void displayMenu();
void addContact();
void viewContacts();
void editContact();
void deleteContact();
void saveContacts(Contact contacts[], int count);
int loadContacts(Contact contacts[]);

int main() {
    int choice;

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Clear newline character from buffer

        switch (choice) {
            case 1:
                addContact();
                break;
            case 2:
                viewContacts();
                break;
            case 3:
                editContact();
                break;
            case 4:
                deleteContact();
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n=== Phone Book Menu ===\n");
    printf("1. Add Contact\n");
    printf("2. View Contacts\n");
    printf("3. Edit Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Exit\n");
}

void addContact() {
    Contact newContact;
    FILE *file = fopen(FILE_NAME, "a");

    if (!file) {
        perror("Could not open file");
        return;
    }

    printf("Enter name: ");
    fgets(newContact.name, NAME_LENGTH, stdin);
    strtok(newContact.name, "\n");  // Removing newline character

    printf("Enter phone number: ");
    fgets(newContact.phone, PHONE_LENGTH, stdin);
    strtok(newContact.phone, "\n");  // Removing newline character

    fprintf(file, "%s;%s\n", newContact.name, newContact.phone);
    fclose(file);
    printf("Contact added successfully!\n");
}

void viewContacts() {
    Contact contacts[MAX_CONTACTS];
    int count = loadContacts(contacts);
    printf("\n=== Contact List ===\n");

    for (int i = 0; i < count; ++i) {
        printf("%d. %s - %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

void editContact() {
    Contact contacts[MAX_CONTACTS];
    int count = loadContacts(contacts);
    int choice;

    viewContacts();

    printf("Select contact number to edit: ");
    scanf("%d", &choice);
    getchar();  // Clear newline character from buffer

    if (choice < 1 || choice > count) {
        printf("Invalid choice.\n");
        return;
    }

    printf("Enter new name (leave blank to keep current): ");
    char newName[NAME_LENGTH];
    fgets(newName, NAME_LENGTH, stdin);
    strtok(newName, "\n");  // Removing newline character
    
    printf("Enter new phone number (leave blank to keep current): ");
    char newPhone[PHONE_LENGTH];
    fgets(newPhone, PHONE_LENGTH, stdin);
    strtok(newPhone, "\n");  // Removing newline character

    if (strlen(newName) != 0) {
        strcpy(contacts[choice - 1].name, newName);
    }
    if (strlen(newPhone) != 0) {
        strcpy(contacts[choice - 1].phone, newPhone);
    }

    saveContacts(contacts, count);
    printf("Contact updated successfully!\n");
}

void deleteContact() {
    Contact contacts[MAX_CONTACTS];
    int count = loadContacts(contacts);
    int choice;

    viewContacts();

    printf("Select contact number to delete: ");
    scanf("%d", &choice);
    getchar();  // Clear newline character from buffer

    if (choice < 1 || choice > count) {
        printf("Invalid choice.\n");
        return;
    }

    for (int i = choice - 1; i < count - 1; ++i) {
        contacts[i] = contacts[i + 1];
    }
    contacts[count - 1] = (Contact){"", ""}; // Clear last contact

    saveContacts(contacts, count - 1);
    printf("Contact deleted successfully!\n");
}

void saveContacts(Contact contacts[], int count) {
    FILE *file = fopen(FILE_NAME, "w");

    if (!file) {
        perror("Could not open file");
        return;
    }

    for (int i = 0; i < count; ++i) {
        fprintf(file, "%s;%s\n", contacts[i].name, contacts[i].phone);
    }
    fclose(file);
}

int loadContacts(Contact contacts[]) {
    FILE *file = fopen(FILE_NAME, "r");
    int count = 0;

    if (!file) {
        return 0;  // Return 0 if file does not exist
    }

    while (fscanf(file, "%49[^;];%14[^\n]\n", contacts[count].name, contacts[count].phone) != EOF) {
        count++;
    }

    fclose(file);
    return count;
}