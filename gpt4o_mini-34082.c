//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: invasive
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

void initializePhoneBook(PhoneBook* pb) {
    pb->count = 0;
}

void addContact(PhoneBook* pb) {
    if (pb->count >= MAX_CONTACTS) {
        printf("Phone book is full, cannot add more contacts.\n");
        return;
    }
    
    Contact newContact;
    printf("Enter name: ");
    scanf(" %[^\n]", newContact.name);
    printf("Enter phone number: ");
    scanf(" %[^\n]", newContact.phone);
    
    pb->contacts[pb->count] = newContact;
    pb->count++;
    printf("Contact added successfully.\n");
}

void displayContacts(const PhoneBook* pb) {
    if (pb->count == 0) {
        printf("No contacts in the phone book.\n");
        return;
    }
    
    printf("Contacts:\n");
    for (int i = 0; i < pb->count; i++) {
        printf("%d. %s - %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
}

void searchContact(const PhoneBook* pb) {
    char searchName[NAME_LENGTH];
    printf("Enter name to search: ");
    scanf(" %[^\n]", searchName);
    
    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(pb->contacts[i].name, searchName) == 0) {
            printf("Found: %s - %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void deleteContact(PhoneBook* pb) {
    char deleteName[NAME_LENGTH];
    printf("Enter name to delete: ");
    scanf(" %[^\n]", deleteName);
    
    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(pb->contacts[i].name, deleteName) == 0) {
            for (int j = i; j < pb->count - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1];
            }
            pb->count--;
            printf("Contact deleted successfully.\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

void saveContacts(const PhoneBook* pb) {
    FILE* file = fopen("phonebook.txt", "w");
    if (!file) {
        printf("Error saving contacts.\n");
        return;
    }
    
    for (int i = 0; i < pb->count; i++) {
        fprintf(file, "%s,%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    
    fclose(file);
    printf("Contacts saved to phonebook.txt.\n");
}

void loadContacts(PhoneBook* pb) {
    FILE* file = fopen("phonebook.txt", "r");
    if (!file) {
        printf("No saved contacts found.\n");
        return;
    }
    
    pb->count = 0;
    while (fscanf(file, " %49[^,],%14[^\n]\n", pb->contacts[pb->count].name, pb->contacts[pb->count].phone) == 2) {
        pb->count++;
    }
    
    fclose(file);
    printf("Contacts loaded successfully.\n");
}

void showMenu() {
    printf("\nPhone Book Menu:\n");
    printf("1. Add Contact\n");
    printf("2. Display Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Load Contacts\n");
    printf("7. Exit\n");
    printf("Choose an option: ");
}

int main() {
    PhoneBook pb;
    initializePhoneBook(&pb);
    loadContacts(&pb);
    
    int choice;
    do {
        showMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1: addContact(&pb); break;
            case 2: displayContacts(&pb); break;
            case 3: searchContact(&pb); break;
            case 4: deleteContact(&pb); break;
            case 5: saveContacts(&pb); break;
            case 6: loadContacts(&pb); break;
            case 7: printf("Exiting..."); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
    return 0;
}