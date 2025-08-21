//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: surprised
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
    int totalContacts;
} PhoneBook;

void initializePhoneBook(PhoneBook *pb) {
    pb->totalContacts = 0;
}

void addContact(PhoneBook *pb) {
    if (pb->totalContacts < MAX_CONTACTS) {
        Contact newContact;
        printf("Enter name: ");
        fgets(newContact.name, NAME_LENGTH, stdin);
        newContact.name[strcspn(newContact.name, "\n")] = 0; // remove newline

        printf("Enter phone number: ");
        fgets(newContact.phone, PHONE_LENGTH, stdin);
        newContact.phone[strcspn(newContact.phone, "\n")] = 0; // remove newline

        pb->contacts[pb->totalContacts] = newContact;
        pb->totalContacts++;
        printf("Contact added: %s, %s\n", newContact.name, newContact.phone);
    } else {
        printf("Phone Book is full! Cannot add more contacts.\n");
    }
}

void displayContacts(PhoneBook *pb) {
    printf("\n--- Phone Book Contacts ---\n");
    for (int i = 0; i < pb->totalContacts; i++) {
        printf("%d. %s - %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
    if (pb->totalContacts == 0) {
        printf("No contacts in the phone book.\n");
    }
}

void searchContact(PhoneBook *pb) {
    char searchName[NAME_LENGTH];
    printf("Enter the name to search: ");
    fgets(searchName, NAME_LENGTH, stdin);
    searchName[strcspn(searchName, "\n")] = 0; // remove newline

    printf("\n--- Search Results for '%s' ---\n", searchName);
    for (int i = 0; i < pb->totalContacts; i++) {
        if (strcasecmp(pb->contacts[i].name, searchName) == 0) {
            printf("Found: %s - %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            return;
        }
    }
    printf("No contact found with the name '%s'.\n", searchName);
}

void deleteContact(PhoneBook *pb) {
    int i, option;
    displayContacts(pb);
    printf("Enter the number of the contact to delete: ");
    scanf("%d", &option);
    getchar(); // consume newline
    if (option >0 && option <= pb->totalContacts) {
        for (i = option - 1; i < pb->totalContacts - 1; i++) {
            pb->contacts[i] = pb->contacts[i + 1];
        }
        pb->totalContacts--;
        printf("Contact deleted successfully!\n");
    } else {
        printf("Invalid selection!\n");
    }
}

void saveToFile(PhoneBook *pb) {
    FILE *file = fopen("phonebook.txt", "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    for (int i = 0; i < pb->totalContacts; i++) {
        fprintf(file, "%s\n%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved to phonebook.txt\n");
}

void loadFromFile(PhoneBook *pb) {
    FILE *file = fopen("phonebook.txt", "r");
    if (file == NULL) {
        printf("No saved phone book found. Starting fresh!\n");
        return;
    }
    while (fgets(pb->contacts[pb->totalContacts].name, NAME_LENGTH, file) != NULL && 
           fgets(pb->contacts[pb->totalContacts].phone, PHONE_LENGTH, file) != NULL) {
        pb->contacts[pb->totalContacts].name[strcspn(pb->contacts[pb->totalContacts].name, "\n")] = 0; // remove newline
        pb->contacts[pb->totalContacts].phone[strcspn(pb->contacts[pb->totalContacts].phone, "\n")] = 0; // remove newline
        pb->totalContacts++;
    }
    fclose(file);
    printf("Contacts loaded from phonebook.txt\n");
}

int main() {
    PhoneBook myPhoneBook;
    initializePhoneBook(&myPhoneBook);
    
    loadFromFile(&myPhoneBook);
    
    int choice;

    do {
        printf("\n--- Phone Book Menu ---\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save Contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                addContact(&myPhoneBook);
                break;
            case 2:
                displayContacts(&myPhoneBook);
                break;
            case 3:
                searchContact(&myPhoneBook);
                break;
            case 4:
                deleteContact(&myPhoneBook);
                break;
            case 5:
                saveToFile(&myPhoneBook);
                break;
            case 6:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}