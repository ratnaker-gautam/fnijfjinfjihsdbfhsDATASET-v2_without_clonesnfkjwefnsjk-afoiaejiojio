//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: future-proof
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

void initializePhoneBook(PhoneBook *phoneBook) {
    phoneBook->count = 0;
}

int addContact(PhoneBook *phoneBook, const char *name, const char *phone) {
    if (phoneBook->count >= MAX_CONTACTS) {
        return -1; // PhoneBook is full
    }
    
    strncpy(phoneBook->contacts[phoneBook->count].name, name, NAME_LENGTH);
    strncpy(phoneBook->contacts[phoneBook->count].phone, phone, PHONE_LENGTH);
    phoneBook->count++;
    return 0; // Successfully added
}

void displayContacts(const PhoneBook *phoneBook) {
    printf("\n--- Phone Book Contacts ---\n");
    for (int i = 0; i < phoneBook->count; i++) {
        printf("Contact %d: %s - %s\n", i + 1, phoneBook->contacts[i].name, phoneBook->contacts[i].phone);
    }
    printf("---------------------------\n");
}

Contact* searchContact(const PhoneBook *phoneBook, const char *name) {
    for (int i = 0; i < phoneBook->count; i++) {
        if (strcmp(phoneBook->contacts[i].name, name) == 0) {
            return &phoneBook->contacts[i]; // Contact found
        }
    }
    return NULL; // Contact not found
}

int deleteContact(PhoneBook *phoneBook, const char *name) {
    for (int i = 0; i < phoneBook->count; i++) {
        if (strcmp(phoneBook->contacts[i].name, name) == 0) {
            // Overwrite the contact with the last one and decrement the count
            phoneBook->contacts[i] = phoneBook->contacts[phoneBook->count - 1];
            phoneBook->count--;
            return 0; // Successfully deleted
        }
    }
    return -1; // Contact not found
}

void saveToFile(const PhoneBook *phoneBook, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file for writing");
        return;
    }

    for (int i = 0; i < phoneBook->count; i++) {
        fprintf(file, "%s,%s\n", phoneBook->contacts[i].name, phoneBook->contacts[i].phone);
    }
    
    fclose(file);
}

void loadFromFile(PhoneBook *phoneBook, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file for reading");
        return;
    }

    while (fscanf(file, "%49[^,],%14s\n", phoneBook->contacts[phoneBook->count].name, phoneBook->contacts[phoneBook->count].phone) == 2) {
        phoneBook->count++;
    }
    
    fclose(file);
}

void menu() {
    printf("\n--- Phone Book Menu ---\n");
    printf("1. Add Contact\n");
    printf("2. Display Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts to File\n");
    printf("6. Load Contacts from File\n");
    printf("7. Exit\n");
}

int main() {
    PhoneBook phoneBook;
    initializePhoneBook(&phoneBook);
    int option;
    char name[NAME_LENGTH], phone[PHONE_LENGTH];

    do {
        menu();
        printf("Choose an option: ");
        scanf("%d", &option);
        getchar(); // Clear newline character

        switch (option) {
            case 1:
                printf("Enter Name: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                printf("Enter Phone: ");
                fgets(phone, PHONE_LENGTH, stdin);
                phone[strcspn(phone, "\n")] = 0; // Remove newline character
                if (addContact(&phoneBook, name, phone) == 0) {
                    printf("Contact added successfully!\n");
                } else {
                    printf("PhoneBook is full. Cannot add contact.\n");
                }
                break;
            case 2:
                displayContacts(&phoneBook);
                break;
            case 3:
                printf("Enter Name to search: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                Contact *foundContact = searchContact(&phoneBook, name);
                if (foundContact) {
                    printf("Found Contact: %s - %s\n", foundContact->name, foundContact->phone);
                } else {
                    printf("Contact not found.\n");
                }
                break;
            case 4:
                printf("Enter Name to delete: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline character
                if (deleteContact(&phoneBook, name) == 0) {
                    printf("Contact deleted successfully!\n");
                } else {
                    printf("Contact not found.\n");
                }
                break;
            case 5:
                saveToFile(&phoneBook, "contacts.txt");
                printf("Contacts saved to contacts.txt\n");
                break;
            case 6:
                loadFromFile(&phoneBook, "contacts.txt");
                printf("Contacts loaded from contacts.txt\n");
                break;
            case 7:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
                break;
        }
    } while (option != 7);
    
    return 0;
}