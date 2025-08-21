//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: configurable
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
    int size;
} PhoneBook;

// Function prototypes
void initializePhoneBook(PhoneBook *pb);
int addContact(PhoneBook *pb, const char *name, const char *phone);
void listContacts(const PhoneBook *pb);
int searchContact(const PhoneBook *pb, const char *name);
void displayContact(const Contact *contact);
void saveContactsToFile(const PhoneBook *pb, const char *filename);
void loadContactsFromFile(PhoneBook *pb, const char *filename);
void displayMenu();

int main() {
    PhoneBook phoneBook;
    initializePhoneBook(&phoneBook);
    loadContactsFromFile(&phoneBook, "contacts.txt");

    int choice;
    char name[NAME_LENGTH], phone[PHONE_LENGTH];

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume newline character

        switch (choice) {
            case 1:
                printf("Enter name: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character

                printf("Enter phone: ");
                fgets(phone, PHONE_LENGTH, stdin);
                phone[strcspn(phone, "\n")] = 0; // Remove newline character

                if (addContact(&phoneBook, name, phone)) {
                    printf("Contact added successfully.\n");
                } else {
                    printf("Phone book is full. Cannot add contact.\n");
                }
                break;
            case 2:
                listContacts(&phoneBook);
                break;
            case 3:
                printf("Enter name to search: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character

                int index = searchContact(&phoneBook, name);
                if (index != -1) {
                    displayContact(&phoneBook.contacts[index]);
                } else {
                    printf("Contact not found.\n");
                }
                break;
            case 4:
                saveContactsToFile(&phoneBook, "contacts.txt");
                printf("Contacts saved to file.\n");
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}

void initializePhoneBook(PhoneBook *pb) {
    pb->size = 0;
}

int addContact(PhoneBook *pb, const char *name, const char *phone) {
    if (pb->size >= MAX_CONTACTS) {
        return 0; // Phone book is full
    }
    strcpy(pb->contacts[pb->size].name, name);
    strcpy(pb->contacts[pb->size].phone, phone);
    pb->size++;
    return 1; // Successfully added
}

void listContacts(const PhoneBook *pb) {
    if (pb->size == 0) {
        printf("No contacts available.\n");
        return;
    }
    printf("Contacts:\n");
    for (int i = 0; i < pb->size; i++) {
        displayContact(&pb->contacts[i]);
    }
}

int searchContact(const PhoneBook *pb, const char *name) {
    for (int i = 0; i < pb->size; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            return i; // Contact found, return index
        }
    }
    return -1; // Contact not found
}

void displayContact(const Contact *contact) {
    printf("Name: %s, Phone: %s\n", contact->name, contact->phone);
}

void saveContactsToFile(const PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open file for writing");
        return;
    }
    for (int i = 0; i < pb->size; i++) {
        fprintf(file, "%s,%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    fclose(file);
}

void loadContactsFromFile(PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return; // File may not exist, that's okay
    }
    char line[NAME_LENGTH + PHONE_LENGTH + 2];
    while (fgets(line, sizeof(line), file)) {
        char *comma = strchr(line, ',');
        if (comma) {
            *comma = '\0'; // Split line into name and phone
            char *phone = comma + 1;
            phone[strcspn(phone, "\n")] = 0; // Remove newline character
            addContact(pb, line, phone);
        }
    }
    fclose(file);
}

void displayMenu() {
    printf("\n--- Phone Book Menu ---\n");
    printf("1. Add Contact\n");
    printf("2. List Contacts\n");
    printf("3. Search for a Contact\n");
    printf("4. Save Contacts to File\n");
    printf("5. Exit\n");
}