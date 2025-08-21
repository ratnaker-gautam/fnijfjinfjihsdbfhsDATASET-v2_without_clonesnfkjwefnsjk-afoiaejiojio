//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int count;
} PhoneBook;

// Function prototypes
void initializePhoneBook(PhoneBook *pb);
void addContact(PhoneBook *pb);
void viewContacts(const PhoneBook *pb);
void searchContact(const PhoneBook *pb);
void deleteContact(PhoneBook *pb);
void saveToFile(const PhoneBook *pb, const char *filename);
void loadFromFile(PhoneBook *pb, const char *filename);
void displayMenu();

int main() {
    PhoneBook phoneBook;
    initializePhoneBook(&phoneBook);
    loadFromFile(&phoneBook, "contacts.txt");

    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume newline after number input

        switch (choice) {
            case 1:
                addContact(&phoneBook);
                break;
            case 2:
                viewContacts(&phoneBook);
                break;
            case 3:
                searchContact(&phoneBook);
                break;
            case 4:
                deleteContact(&phoneBook);
                break;
            case 5:
                saveToFile(&phoneBook, "contacts.txt");
                printf("Contacts saved to file.\n");
                break;
            case 6:
                printf("Exiting the Phone Book. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}

void initializePhoneBook(PhoneBook *pb) {
    pb->count = 0;
}

void addContact(PhoneBook *pb) {
    if (pb->count >= MAX_CONTACTS) {
        printf("Phone book is full, cannot add more contacts.\n");
        return;
    }
    
    Contact newContact;
    printf("Enter name: ");
    fgets(newContact.name, NAME_LENGTH, stdin);
    newContact.name[strcspn(newContact.name, "\n")] = 0; // Remove newline character

    printf("Enter phone number: ");
    fgets(newContact.phone, PHONE_LENGTH, stdin);
    newContact.phone[strcspn(newContact.phone, "\n")] = 0; // Remove newline character

    pb->contacts[pb->count++] = newContact;
    printf("Contact added successfully!\n");
}

void viewContacts(const PhoneBook *pb) {
    if (pb->count == 0) {
        printf("No contacts in phone book.\n");
        return;
    }

    printf("\n--- Phone Book Contacts ---\n");
    for (int i = 0; i < pb->count; i++) {
        printf("%d. %s - %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
    printf("---------------------------\n");
}

void searchContact(const PhoneBook *pb) {
    char searchName[NAME_LENGTH];
    printf("Enter name to search: ");
    fgets(searchName, NAME_LENGTH, stdin);
    searchName[strcspn(searchName, "\n")] = 0; // Remove newline character

    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(pb->contacts[i].name, searchName) == 0) { // Case insensitive search
            printf("Found: %s - %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void deleteContact(PhoneBook *pb) {
    char deleteName[NAME_LENGTH];
    printf("Enter name to delete: ");
    fgets(deleteName, NAME_LENGTH, stdin);
    deleteName[strcspn(deleteName, "\n")] = 0; // Remove newline character

    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(pb->contacts[i].name, deleteName) == 0) {
            for (int j = i; j < pb->count - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1]; // Shift contacts left
            }
            pb->count--;
            printf("Contact deleted successfully!\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

void saveToFile(const PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Failed to open file for writing.\n");
        return;
    }

    for (int i = 0; i < pb->count; i++) {
        fprintf(file, "%s;%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    fclose(file);
}

void loadFromFile(PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No previous data found, starting fresh.\n");
        return;
    }

    while (fscanf(file, "%49[^;];%14[^\n]\n", pb->contacts[pb->count].name, pb->contacts[pb->count].phone) == 2) {
        pb->count++;
        if (pb->count >= MAX_CONTACTS) break;
    }
    fclose(file);
}

void displayMenu() {
    printf("\n--- Phone Book Menu ---\n");
    printf("1. Add Contact\n");
    printf("2. View Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Exit\n");
}