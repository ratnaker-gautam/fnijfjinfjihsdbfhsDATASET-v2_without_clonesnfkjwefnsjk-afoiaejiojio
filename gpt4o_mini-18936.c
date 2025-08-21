//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int count;
} PhoneBook;

// Function declarations
void addContact(PhoneBook *pb);
void displayContacts(const PhoneBook *pb);
void searchContact(const PhoneBook *pb);
void deleteContact(PhoneBook *pb);
void saveContacts(const PhoneBook *pb);
void loadContacts(PhoneBook *pb);
void displayMenu();
void clearBuffer();

int main() {
    PhoneBook pb;
    pb.count = 0;

    loadContacts(&pb);
    
    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1:
                addContact(&pb);
                break;
            case 2:
                displayContacts(&pb);
                break;
            case 3:
                searchContact(&pb);
                break;
            case 4:
                deleteContact(&pb);
                break;
            case 5:
                saveContacts(&pb);
                break;
            case 6:
                printf("Exiting the Phone Book. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please choose again.\n");
        }
    } while (choice != 6);

    return 0;
}

void addContact(PhoneBook *pb) {
    if (pb->count >= MAX_CONTACTS) {
        printf("Phone Book is full! Cannot add more contacts.\n");
        return;
    }

    printf("Enter name: ");
    fgets(pb->contacts[pb->count].name, MAX_NAME_LENGTH, stdin);
    pb->contacts[pb->count].name[strcspn(pb->contacts[pb->count].name, "\n")] = 0; // Remove newline character

    printf("Enter phone number: ");
    fgets(pb->contacts[pb->count].phone, MAX_PHONE_LENGTH, stdin);
    pb->contacts[pb->count].phone[strcspn(pb->contacts[pb->count].phone, "\n")] = 0; // Remove newline character

    pb->count++;
    printf("Contact added successfully!\n");
}

void displayContacts(const PhoneBook *pb) {
    if (pb->count == 0) {
        printf("No contacts to display!\n");
        return;
    }

    printf("\n---- Phone Book Contacts ----\n");
    for (int i = 0; i < pb->count; i++) {
        printf("Contact %d:\n", i + 1);
        printf("Name: %s\n", pb->contacts[i].name);
        printf("Phone: %s\n", pb->contacts[i].phone);
        printf("-----------------------------\n");
    }
}

void searchContact(const PhoneBook *pb) {
    char name[MAX_NAME_LENGTH];
    printf("Enter the name to search: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character

    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            printf("Contact found:\n");
            printf("Name: %s\n", pb->contacts[i].name);
            printf("Phone: %s\n", pb->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void deleteContact(PhoneBook *pb) {
    char name[MAX_NAME_LENGTH];
    printf("Enter the name to delete: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character

    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            for (int j = i; j < pb->count - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1];
            }
            pb->count--;
            printf("Contact deleted successfully!\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

void saveContacts(const PhoneBook *pb) {
    FILE *file = fopen("contacts.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < pb->count; i++) {
        fprintf(file, "%s\n%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved successfully!\n");
}

void loadContacts(PhoneBook *pb) {
    FILE *file = fopen("contacts.txt", "r");
    if (!file) {
        printf("No previous contacts found, starting fresh.\n");
        return;
    }

    while (fgets(pb->contacts[pb->count].name, MAX_NAME_LENGTH, file) &&
           fgets(pb->contacts[pb->count].phone, MAX_PHONE_LENGTH, file)) {
        pb->contacts[pb->count].name[strcspn(pb->contacts[pb->count].name, "\n")] = 0; // Remove newline
        pb->contacts[pb->count].phone[strcspn(pb->contacts[pb->count].phone, "\n")] = 0; // Remove newline
        pb->count++;
        if (pb->count >= MAX_CONTACTS) break;
    }
    fclose(file);
    printf("Contacts loaded successfully!\n");
}

void displayMenu() {
    printf("\n----- Phone Book Menu -----\n");
    printf("1. Add Contact\n");
    printf("2. Display Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Exit\n");
}

void clearBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}