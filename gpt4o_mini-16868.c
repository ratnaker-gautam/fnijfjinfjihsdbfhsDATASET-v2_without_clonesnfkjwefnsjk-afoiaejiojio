//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: lively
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

void addContact(PhoneBook *pb);
void viewContacts(PhoneBook *pb);
void searchContact(PhoneBook *pb);
void deleteContact(PhoneBook *pb);
void showMenu();

int main() {
    PhoneBook phoneBook;
    phoneBook.count = 0;

    int choice;

    do {
        showMenu();
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // consume newline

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
                printf("Exiting the Phone Book. Have a great day!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
        printf("\n");
    } while (choice != 5);

    return 0;
}

void showMenu() {
    printf("======================================\n");
    printf("           PHONE BOOK MENU           \n");
    printf("======================================\n");
    printf("1. Add Contact\n");
    printf("2. View Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Exit\n");
    printf("======================================\n");
}

void addContact(PhoneBook *pb) {
    if (pb->count < MAX_CONTACTS) {
        printf("Enter Name: ");
        fgets(pb->contacts[pb->count].name, NAME_LENGTH, stdin);
        pb->contacts[pb->count].name[strcspn(pb->contacts[pb->count].name, "\n")] = 0; // remove newline

        printf("Enter Phone: ");
        fgets(pb->contacts[pb->count].phone, PHONE_LENGTH, stdin);
        pb->contacts[pb->count].phone[strcspn(pb->contacts[pb->count].phone, "\n")] = 0; // remove newline

        pb->count++;
        printf("Contact added successfully!\n");
    } else {
        printf("Phone book is full! Can't add more contacts.\n");
    }
}

void viewContacts(PhoneBook *pb) {
    printf("Contacts in Phone Book:\n");
    for (int i = 0; i < pb->count; i++) {
        printf("Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }

    if (pb->count == 0) {
        printf("No contacts available in the phone book.\n");
    }
}

void searchContact(PhoneBook *pb) {
    char name[NAME_LENGTH];
    printf("Enter the name to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // remove newline

    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            printf("Contact found - Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            return;
        }
    }
    printf("No contact found with the name '%s'.\n", name);
}

void deleteContact(PhoneBook *pb) {
    char name[NAME_LENGTH];
    printf("Enter the name to delete: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // remove newline

    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            // Shift contacts to the left
            for (int j = i; j < pb->count - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1];
            }
            pb->count--;
            printf("Successfully deleted contact with the name '%s'.\n", name);
            return;
        }
    }
    printf("No contact found with the name '%s'.\n", name);
}