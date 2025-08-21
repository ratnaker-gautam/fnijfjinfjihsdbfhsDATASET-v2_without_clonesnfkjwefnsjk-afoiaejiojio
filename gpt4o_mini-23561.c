//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int totalContacts;
} PhoneBook;

// Function prototypes
void displayMenu();
void addContact(PhoneBook *pb);
void searchContact(PhoneBook *pb);
void deleteContact(PhoneBook *pb);
void displayContacts(PhoneBook *pb);
void saveContacts(PhoneBook *pb, const char *filename);
void loadContacts(PhoneBook *pb, const char *filename);

int main() {
    PhoneBook phoneBook;
    phoneBook.totalContacts = 0;

    // Load contacts from file if it exists
    loadContacts(&phoneBook, "contacts.txt");

    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addContact(&phoneBook);
                break;
            case 2:
                searchContact(&phoneBook);
                break;
            case 3:
                displayContacts(&phoneBook);
                break;
            case 4:
                deleteContact(&phoneBook);
                break;
            case 5:
                saveContacts(&phoneBook, "contacts.txt");
                break;
            case 0:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void displayMenu() {
    printf("\n==== Phone Book Menu ====\n");
    printf("1. Add Contact\n");
    printf("2. Search Contact\n");
    printf("3. Display Contacts\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("0. Exit\n");
}

// Add a new contact to the phone book
void addContact(PhoneBook *pb) {
    if (pb->totalContacts >= MAX_CONTACTS) {
        printf("Phone book is full. Cannot add new contact.\n");
        return;
    }
    Contact newContact;
    printf("Enter Name: ");
    scanf(" %[^\n]s", newContact.name);   
    printf("Enter Phone Number: ");
    scanf(" %[^\n]s", newContact.phone);
  
    pb->contacts[pb->totalContacts++] = newContact;
    printf("Contact added successfully!\n");
}

// Search for a contact in the phone book
void searchContact(PhoneBook *pb) {
    char searchName[MAX_NAME_LENGTH];
    printf("Enter the name of the contact to search: ");
    scanf(" %[^\n]s", searchName);
    
    for (int i = 0; i < pb->totalContacts; i++) {
        if (strcmp(pb->contacts[i].name, searchName) == 0) {
            printf("Contact found - Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

// Delete a contact from the phone book
void deleteContact(PhoneBook *pb) {
    char deleteName[MAX_NAME_LENGTH];
    printf("Enter the name of the contact to delete: ");
    scanf(" %[^\n]s", deleteName);
    
    for (int i = 0; i < pb->totalContacts; i++) {
        if (strcmp(pb->contacts[i].name, deleteName) == 0) {
            for (int j = i; j < pb->totalContacts - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1];
            }
            pb->totalContacts--;
            printf("Contact deleted successfully!\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

// Display all contacts in the phone book
void displayContacts(PhoneBook *pb) {
    if (pb->totalContacts == 0) {
        printf("No contacts to display.\n");
        return;
    }
    printf("\n=== Contacts ===\n");
    for (int i = 0; i < pb->totalContacts; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
}

// Save contacts to a file
void saveContacts(PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < pb->totalContacts; i++) {
        fprintf(file, "%s,%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved successfully!\n");
}

// Load contacts from a file
void loadContacts(PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return;
    }
    while (fscanf(file, "%49[^,],%14[^\n]\n", pb->contacts[pb->totalContacts].name, pb->contacts[pb->totalContacts].phone) == 2) {
        pb->totalContacts++;
    }
    fclose(file);
}