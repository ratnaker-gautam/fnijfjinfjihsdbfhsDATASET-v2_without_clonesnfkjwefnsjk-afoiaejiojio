//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: interoperable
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

void initializePhoneBook(PhoneBook *phoneBook) {
    phoneBook->size = 0;
}

void addContact(PhoneBook *phoneBook) {
    if (phoneBook->size < MAX_CONTACTS) {
        Contact newContact;
        printf("Enter name: ");
        fgets(newContact.name, NAME_LENGTH, stdin);
        newContact.name[strcspn(newContact.name, "\n")] = 0; // Remove newline

        printf("Enter phone number: ");
        fgets(newContact.phone, PHONE_LENGTH, stdin);
        newContact.phone[strcspn(newContact.phone, "\n")] = 0; // Remove newline

        phoneBook->contacts[phoneBook->size++] = newContact;
        printf("Contact added successfully!\n");
    } else {
        printf("Phone book is full, cannot add more contacts.\n");
    }
}

void displayContacts(const PhoneBook *phoneBook) {
    if (phoneBook->size == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("\nPhone Book Contacts:\n");
    for (int i = 0; i < phoneBook->size; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, phoneBook->contacts[i].name, phoneBook->contacts[i].phone);
    }
}

void searchContact(const PhoneBook *phoneBook) {
    char name[NAME_LENGTH];
    printf("Enter the name of the contact to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    for (int i = 0; i < phoneBook->size; i++) {
        if (strcmp(phoneBook->contacts[i].name, name) == 0) {
            printf("Contact found: Name: %s, Phone: %s\n", phoneBook->contacts[i].name, phoneBook->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void deleteContact(PhoneBook *phoneBook) {
    char name[NAME_LENGTH];
    printf("Enter the name of the contact to delete: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    for (int i = 0; i < phoneBook->size; i++) {
        if (strcmp(phoneBook->contacts[i].name, name) == 0) {
            for (int j = i; j < phoneBook->size - 1; j++) {
                phoneBook->contacts[j] = phoneBook->contacts[j + 1];
            }
            phoneBook->size--;
            printf("Contact deleted successfully.\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

void saveContactsToFile(const PhoneBook *phoneBook) {
    FILE *file = fopen("phonebook.txt", "w");
    if (file == NULL) {
        printf("Unable to save contacts to file.\n");
        return;
    }

    for (int i = 0; i < phoneBook->size; i++) {
        fprintf(file, "%s,%s\n", phoneBook->contacts[i].name, phoneBook->contacts[i].phone);
    }

    fclose(file);
    printf("Contacts saved to phonebook.txt.\n");
}

void loadContactsFromFile(PhoneBook *phoneBook) {
    FILE *file = fopen("phonebook.txt", "r");
    if (file == NULL) {
        printf("File not found or unable to open.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%14[^\n]\n", phoneBook->contacts[phoneBook->size].name,
                  phoneBook->contacts[phoneBook->size].phone) == 2) {
        phoneBook->size++;
    }

    fclose(file);
    printf("Contacts loaded from phonebook.txt.\n");
}

int main() {
    PhoneBook phoneBook;
    initializePhoneBook(&phoneBook);
    loadContactsFromFile(&phoneBook);
    int choice;

    do {
        printf("\nPhone Book Menu:\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save Contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To clear newline character from the buffer

        switch (choice) {
            case 1:
                addContact(&phoneBook);
                break;
            case 2:
                displayContacts(&phoneBook);
                break;
            case 3:
                searchContact(&phoneBook);
                break;
            case 4:
                deleteContact(&phoneBook);
                break;
            case 5:
                saveContactsToFile(&phoneBook);
                break;
            case 6:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 6);

    return 0;
}