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
    int totalContacts;
} PhoneBook;

// Function prototypes
void addContact(PhoneBook *pb);
void viewContacts(const PhoneBook *pb);
void searchContact(const PhoneBook *pb);
void deleteContact(PhoneBook *pb);
void saveContacts(const PhoneBook *pb);
void loadContacts(PhoneBook *pb);
void displayMenu();

int main() {
    PhoneBook phoneBook;
    phoneBook.totalContacts = 0;

    loadContacts(&phoneBook);

    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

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
                saveContacts(&phoneBook);
                break;
            case 6:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void displayMenu() {
    printf("\n=== Phone Book ===\n");
    printf("1. Add Contact\n");
    printf("2. View Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Exit\n");
}

void addContact(PhoneBook *pb) {
    if (pb->totalContacts >= MAX_CONTACTS) {
        printf("Phone book is full!\n");
        return;
    }

    printf("Enter name: ");
    fgets(pb->contacts[pb->totalContacts].name, NAME_LENGTH, stdin);
    pb->contacts[pb->totalContacts].name[strcspn(pb->contacts[pb->totalContacts].name, "\n")] = 0; // Remove newline

    printf("Enter phone number: ");
    fgets(pb->contacts[pb->totalContacts].phone, PHONE_LENGTH, stdin);
    pb->contacts[pb->totalContacts].phone[strcspn(pb->contacts[pb->totalContacts].phone, "\n")] = 0; // Remove newline

    pb->totalContacts++;
    printf("Contact added successfully!\n");
}

void viewContacts(const PhoneBook *pb) {
    if (pb->totalContacts == 0) {
        printf("No contacts to display!\n");
        return;
    }

    printf("\n=== Contacts ===\n");
    for (int i = 0; i < pb->totalContacts; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
}

void searchContact(const PhoneBook *pb) {
    char name[NAME_LENGTH];
    printf("Enter the name to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < pb->totalContacts; i++) {
        if (strcasecmp(pb->contacts[i].name, name) == 0) {
            printf("Found: Name: %s, Phone: %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Contact not found!\n");
    }
}

void deleteContact(PhoneBook *pb) {
    char name[NAME_LENGTH];
    printf("Enter the name of the contact to delete: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    int index = -1;
    for (int i = 0; i < pb->totalContacts; i++) {
        if (strcasecmp(pb->contacts[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Contact not found!\n");
        return;
    }

    // Shift contacts to the left
    for (int i = index; i < pb->totalContacts - 1; i++) {
        pb->contacts[i] = pb->contacts[i + 1];
    }

    pb->totalContacts--;
    printf("Contact deleted successfully!\n");
}

void saveContacts(const PhoneBook *pb) {
    FILE *file = fopen("contacts.txt", "w");
    if (!file) {
        printf("Unable to save contacts!\n");
        return;
    }
    
    for (int i = 0; i < pb->totalContacts; i++) {
        fprintf(file, "%s,%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }

    fclose(file);
    printf("Contacts saved successfully!\n");
}

void loadContacts(PhoneBook *pb) {
    FILE *file = fopen("contacts.txt", "r");
    if (!file) {
        return; // No previous contacts to load
    }

    while (fscanf(file, "%49[^,],%14[^\n]\n", pb->contacts[pb->totalContacts].name, pb->contacts[pb->totalContacts].phone) == 2) {
        pb->totalContacts++;
    }

    fclose(file);
}