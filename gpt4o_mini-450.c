//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

typedef struct {
    Contact contacts[MAX_ENTRIES];
    int size;
} PhoneBook;

// Function Prototypes
void addContact(PhoneBook *pb);
void viewContacts(PhoneBook *pb);
void findContact(PhoneBook *pb);
void deleteContact(PhoneBook *pb);
void saveContacts(PhoneBook *pb);
void loadContacts(PhoneBook *pb);
void displayMenu();

int main() {
    PhoneBook pb;
    pb.size = 0;

    loadContacts(&pb);

    int choice;
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Clear newline from input buffer
        switch (choice) {
            case 1:
                addContact(&pb);
                break;
            case 2:
                viewContacts(&pb);
                break;
            case 3:
                findContact(&pb);
                break;
            case 4:
                deleteContact(&pb);
                break;
            case 5:
                saveContacts(&pb);
                break;
            case 6:
                printf("Exiting Phone Book. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n==== Phone Book Menu ====\n");
    printf("1. Add Contact\n");
    printf("2. View Contacts\n");
    printf("3. Find Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Exit\n");
    printf("=========================\n");
    printf("Enter your choice: ");
}

void addContact(PhoneBook *pb) {
    if (pb->size >= MAX_ENTRIES) {
        printf("Phone book is full! Unable to add more contacts.\n");
        return;
    }
    Contact newContact;
    printf("Enter name: ");
    fgets(newContact.name, NAME_LENGTH, stdin);
    strtok(newContact.name, "\n"); // Remove newline character

    printf("Enter phone number: ");
    fgets(newContact.phone, PHONE_LENGTH, stdin);
    strtok(newContact.phone, "\n"); // Remove newline character

    pb->contacts[pb->size] = newContact;
    pb->size++;
    printf("Contact added successfully!\n");
}

void viewContacts(PhoneBook *pb) {
    if (pb->size == 0) {
        printf("No contacts in phone book.\n");
        return;
    }
    printf("\n==== Contacts ====\n");
    for (int i = 0; i < pb->size; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
    printf("==================\n");
}

void findContact(PhoneBook *pb) {
    char name[NAME_LENGTH];
    printf("Enter name of the contact to find: ");
    fgets(name, NAME_LENGTH, stdin);
    strtok(name, "\n"); // Remove newline character

    for (int i = 0; i < pb->size; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            printf("Contact found: Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void deleteContact(PhoneBook *pb) {
    char name[NAME_LENGTH];
    printf("Enter name of the contact to delete: ");
    fgets(name, NAME_LENGTH, stdin);
    strtok(name, "\n"); // Remove newline character

    for (int i = 0; i < pb->size; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            for (int j = i; j < pb->size - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1];
            }
            pb->size--;
            printf("Contact deleted successfully!\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

void saveContacts(PhoneBook *pb) {
    FILE *file = fopen("phonebook.txt", "w");
    if (!file) {
        printf("Error saving contacts!\n");
        return;
    }

    for (int i = 0; i < pb->size; i++) {
        fprintf(file, "%s\n%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved successfully!\n");
}

void loadContacts(PhoneBook *pb) {
    FILE *file = fopen("phonebook.txt", "r");
    if (!file) {
        return; // No file means no contacts to load
    }

    while (fgets(pb->contacts[pb->size].name, NAME_LENGTH, file) != NULL) {
        strtok(pb->contacts[pb->size].name, "\n"); // Remove newline character
        fgets(pb->contacts[pb->size].phone, PHONE_LENGTH, file);
        strtok(pb->contacts[pb->size].phone, "\n"); // Remove newline character
        pb->size++;
    }
    fclose(file);
}