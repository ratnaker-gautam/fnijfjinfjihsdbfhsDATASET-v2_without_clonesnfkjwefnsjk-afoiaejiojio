//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: inquisitive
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

void initializePhoneBook(PhoneBook *pb) {
    pb->count = 0;
}

void addContact(PhoneBook *pb) {
    if (pb->count >= MAX_CONTACTS) {
        printf("Phone book is full. Cannot add more contacts.\n");
        return;
    }
    
    printf("Enter name: ");
    fgets(pb->contacts[pb->count].name, NAME_LENGTH, stdin);
    pb->contacts[pb->count].name[strcspn(pb->contacts[pb->count].name, "\n")] = 0; // Remove newline
    
    printf("Enter phone number: ");
    fgets(pb->contacts[pb->count].phone, PHONE_LENGTH, stdin);
    pb->contacts[pb->count].phone[strcspn(pb->contacts[pb->count].phone, "\n")] = 0; // Remove newline
    
    pb->count++;
    printf("Contact added successfully!\n");
}

void searchContact(PhoneBook *pb) {
    char name[NAME_LENGTH];
    printf("Enter the name to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    for (int i = 0; i < pb->count; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            printf("Found contact: %s - %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void displayContacts(PhoneBook *pb) {
    if (pb->count == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("Contacts in Phonebook:\n");
    for (int i = 0; i < pb->count; i++) {
        printf("%d. %s - %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
}

void showMenu() {
    printf("\n--- Phone Book Menu ---\n");
    printf("1. Add Contact\n");
    printf("2. Search Contact\n");
    printf("3. Display Contacts\n");
    printf("4. Exit\n");
    printf("-----------------------\n");
}

int main() {
    PhoneBook pb;
    initializePhoneBook(&pb);
    
    while (1) {
        showMenu();
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character left by scanf
        
        switch (choice) {
            case 1:
                addContact(&pb);
                break;
            case 2:
                searchContact(&pb);
                break;
            case 3:
                displayContacts(&pb);
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}