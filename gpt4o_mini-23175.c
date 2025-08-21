//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: calm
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
        printf("Phone book is full! Cannot add more contacts.\n");
        return;
    }
    
    Contact newContact;
    printf("Enter Name: ");
    fgets(newContact.name, NAME_LENGTH, stdin);
    strtok(newContact.name, "\n"); // Remove newline character
    printf("Enter Phone: ");
    fgets(newContact.phone, PHONE_LENGTH, stdin);
    strtok(newContact.phone, "\n"); // Remove newline character
    
    pb->contacts[pb->count] = newContact;
    pb->count++;
    printf("Contact added successfully!\n");
}

void displayContacts(const PhoneBook* pb) {
    if (pb->count == 0) {
        printf("No contacts to display.\n");
        return;
    }
    
    printf("\n--- Phone Book Contacts ---\n");
    for (int i = 0; i < pb->count; i++) {
        printf("Contact %d: %s - %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
}

void searchContact(const PhoneBook* pb) {
    char query[NAME_LENGTH];
    printf("Enter name to search: ");
    fgets(query, NAME_LENGTH, stdin);
    strtok(query, "\n"); // Remove newline character
    
    int found = 0;
    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(pb->contacts[i].name, query) == 0) {
            printf("Found: %s - %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Contact not found.\n");
    }
}

void deleteContact(PhoneBook* pb) {
    char query[NAME_LENGTH];
    printf("Enter name to delete: ");
    fgets(query, NAME_LENGTH, stdin);
    strtok(query, "\n"); // Remove newline character
    
    int found = 0;
    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(pb->contacts[i].name, query) == 0) {
            for (int j = i; j < pb->count - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1];
            }
            pb->count--;
            found = 1;
            printf("Contact deleted successfully!\n");
            break;
        }
    }
    
    if (!found) {
        printf("Contact not found.\n");
    }
}

void savePhoneBook(const PhoneBook* pb) {
    FILE* file = fopen("phonebook.txt", "w");
    
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }
    
    for (int i = 0; i < pb->count; i++) {
        fprintf(file, "%s\n%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    
    fclose(file);
    printf("Phone book saved successfully!\n");
}

void loadPhoneBook(PhoneBook* pb) {
    FILE* file = fopen("phonebook.txt", "r");
    
    if (file == NULL) {
        printf("No saved phone book found.\n");
        return;
    }
    
    while (fgets(pb->contacts[pb->count].name, NAME_LENGTH, file) != NULL &&
           fgets(pb->contacts[pb->count].phone, PHONE_LENGTH, file) != NULL) {
        strtok(pb->contacts[pb->count].name, "\n"); // Remove newline character
        strtok(pb->contacts[pb->count].phone, "\n"); // Remove newline character
        pb->count++;
    }
    
    fclose(file);
    printf("Phone book loaded successfully!\n");
}

int main() {
    PhoneBook phoneBook;
    initializePhoneBook(&phoneBook);
    loadPhoneBook(&phoneBook);
    
    int choice;
    do {
        printf("\n--- Phone Book Menu ---\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save Phone Book\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character left by scanf
        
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
                savePhoneBook(&phoneBook);
                break;
            case 6:
                printf("Exiting the phone book.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}