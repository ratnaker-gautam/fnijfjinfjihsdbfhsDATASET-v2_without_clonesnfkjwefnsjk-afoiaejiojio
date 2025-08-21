//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: Donald Knuth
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

void initializePhoneBook(PhoneBook *pb) {
    pb->size = 0;
}

void addContact(PhoneBook *pb, const char *name, const char *phone) {
    if (pb->size < MAX_CONTACTS) {
        strcpy(pb->contacts[pb->size].name, name);
        strcpy(pb->contacts[pb->size].phone, phone);
        pb->size++;
    } else {
        printf("Phone book is full! Cannot add more contacts.\n");
    }
}

void displayContacts(const PhoneBook *pb) {
    printf("\nContacts List:\n");
    for (int i = 0; i < pb->size; i++) {
        printf("Contact %d:\n", i + 1);
        printf("Name: %s\n", pb->contacts[i].name);
        printf("Phone: %s\n\n", pb->contacts[i].phone);
    }
}

int findContactIndex(const PhoneBook *pb, const char *name) {
    for (int i = 0; i < pb->size; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void editContact(PhoneBook *pb, const char *name, const char *newPhone) {
    int index = findContactIndex(pb, name);
    if (index != -1) {
        strcpy(pb->contacts[index].phone, newPhone);
        printf("Contact updated successfully!\n");
    } else {
        printf("Contact not found!\n");
    }
}

void deleteContact(PhoneBook *pb, const char *name) {
    int index = findContactIndex(pb, name);
    if (index != -1) {
        for (int i = index; i < pb->size - 1; i++) {
            pb->contacts[i] = pb->contacts[i + 1]; // Move contacts left
        }
        pb->size--;
        printf("Contact deleted successfully!\n");
    } else {
        printf("Contact not found!\n");
    }
}

void menu() {
    printf("\n--- Phone Book Menu ---\n");
    printf("1. Add Contact\n");
    printf("2. Display Contacts\n");
    printf("3. Edit Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Exit\n");
    printf("------------------------\n");
}

int main() {
    PhoneBook phoneBook;
    initializePhoneBook(&phoneBook);

    int choice;
    char name[NAME_LENGTH], phone[PHONE_LENGTH];

    do {
        menu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline character from input buffer

        switch (choice) {
            case 1:
                printf("Enter name: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline character

                printf("Enter phone number: ");
                fgets(phone, PHONE_LENGTH, stdin);
                phone[strcspn(phone, "\n")] = '\0'; // Remove newline character

                addContact(&phoneBook, name, phone);
                break;
            case 2:
                displayContacts(&phoneBook);
                break;
            case 3:
                printf("Enter name of contact to edit: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline character

                printf("Enter new phone number: ");
                fgets(phone, PHONE_LENGTH, stdin);
                phone[strcspn(phone, "\n")] = '\0'; // Remove newline character

                editContact(&phoneBook, name, phone);
                break;
            case 4:
                printf("Enter name of contact to delete: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = '\0'; // Remove newline character

                deleteContact(&phoneBook, name);
                break;
            case 5:
                printf("Exiting the phone book. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}