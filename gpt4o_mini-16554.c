//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 15

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} Contact;

typedef struct {
    Contact contacts[MAX_ENTRIES];
    int count;
} PhoneBook;

void initializePhoneBook(PhoneBook* pb) {
    pb->count = 0;
}

void addContact(PhoneBook* pb) {
    if (pb->count >= MAX_ENTRIES) {
        printf("Phone book is full! Cannot add more contacts.\n");
        return;
    }
    
    printf("Enter name: ");
    fgets(pb->contacts[pb->count].name, MAX_NAME_LEN, stdin);
    pb->contacts[pb->count].name[strcspn(pb->contacts[pb->count].name, "\n")] = 0;
    
    printf("Enter phone: ");
    fgets(pb->contacts[pb->count].phone, MAX_PHONE_LEN, stdin);
    pb->contacts[pb->count].phone[strcspn(pb->contacts[pb->count].phone, "\n")] = 0;
    
    pb->count++;
    printf("Contact added successfully!\n");
}

void listContacts(PhoneBook* pb) {
    if (pb->count == 0) {
        printf("No contacts to display.\n");
        return;
    }
    
    printf("\nPhone Book Contacts:\n");
    for (int i = 0; i < pb->count; i++) {
        printf("Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    printf("\n");
}

void searchContact(PhoneBook* pb) {
    char searchName[MAX_NAME_LEN];
    printf("Enter name to search: ");
    fgets(searchName, MAX_NAME_LEN, stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(pb->contacts[i].name, searchName) == 0) {
            printf("Found Contact - Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Contact with name '%s' not found.\n", searchName);
    }
}

void editContact(PhoneBook* pb) {
    char searchName[MAX_NAME_LEN];
    printf("Enter name to edit: ");
    fgets(searchName, MAX_NAME_LEN, stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(pb->contacts[i].name, searchName) == 0) {
            printf("Editing Contact - Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            printf("Enter new name: ");
            fgets(pb->contacts[i].name, MAX_NAME_LEN, stdin);
            pb->contacts[i].name[strcspn(pb->contacts[i].name, "\n")] = 0;
            printf("Enter new phone: ");
            fgets(pb->contacts[i].phone, MAX_PHONE_LEN, stdin);
            pb->contacts[i].phone[strcspn(pb->contacts[i].phone, "\n")] = 0;
            printf("Contact updated successfully!\n");
            return;
        }
    }
    
    printf("Contact with name '%s' not found.\n", searchName);
}

void deleteContact(PhoneBook* pb) {
    char searchName[MAX_NAME_LEN];
    printf("Enter name to delete: ");
    fgets(searchName, MAX_NAME_LEN, stdin);
    searchName[strcspn(searchName, "\n")] = 0;

    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(pb->contacts[i].name, searchName) == 0) {
            for (int j = i; j < pb->count - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1];
            }
            pb->count--;
            printf("Contact deleted successfully!\n");
            return;
        }
    }
    
    printf("Contact with name '%s' not found.\n", searchName);
}

void displayMenu() {
    printf("\n--- Phone Book Menu ---\n");
    printf("1. Add Contact\n");
    printf("2. List Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Edit Contact\n");
    printf("5. Delete Contact\n");
    printf("6. Exit\n");
    printf("-----------------------\n");
}

int main() {
    PhoneBook pb;
    initializePhoneBook(&pb);
    int choice;

    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // clear the newline from buffer

        switch (choice) {
            case 1: addContact(&pb); break;
            case 2: listContacts(&pb); break;
            case 3: searchContact(&pb); break;
            case 4: editContact(&pb); break;
            case 5: deleteContact(&pb); break;
            case 6: printf("Exiting program. Goodbye!\n"); break;
            default: printf("Invalid option. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}