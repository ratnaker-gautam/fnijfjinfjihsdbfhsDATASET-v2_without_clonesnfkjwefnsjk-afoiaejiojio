//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: multivariable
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

void addContact(Contact contacts[], int *count) {
    if (*count >= MAX_CONTACTS) {
        printf("Phone book is full! Cannot add more contacts.\n");
        return;
    }
    
    printf("Enter name: ");
    getchar();  // to consume the newline character left in the buffer
    fgets(contacts[*count].name, NAME_LENGTH, stdin);
    contacts[*count].name[strcspn(contacts[*count].name, "\n")] = 0;  // Remove newline at end

    printf("Enter phone number: ");
    fgets(contacts[*count].phone, PHONE_LENGTH, stdin);
    contacts[*count].phone[strcspn(contacts[*count].phone, "\n")] = 0;  // Remove newline at end

    (*count)++;
    printf("Contact added successfully!\n");
}

void listContacts(const Contact contacts[], int count) {
    if (count == 0) {
        printf("No contacts available.\n");
        return;
    }
    
    printf("Current Contacts:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

void searchContact(const Contact contacts[], int count) {
    char searchName[NAME_LENGTH];
    printf("Enter name to search: ");
    getchar();
    fgets(searchName, NAME_LENGTH, stdin);
    searchName[strcspn(searchName, "\n")] = 0;  // Remove newline at end

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, searchName) == 0) {
            printf("Found Contact - Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Contact not found.\n");
    }
}

void deleteContact(Contact contacts[], int *count) {
    if (*count == 0) {
        printf("No contacts available to delete.\n");
        return;
    }

    int index;
    listContacts(contacts, *count);
    printf("Enter the number of the contact to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > *count) {
        printf("Invalid contact number!\n");
        return;
    }

    for (int i = index - 1; i < *count - 1; i++) {
        contacts[i] = contacts[i + 1];
    }
    (*count)--;
    printf("Contact deleted successfully!\n");
}

void saveContacts(const Contact contacts[], int count) {
    FILE *file = fopen("contacts.txt", "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved to 'contacts.txt'.\n");
}

void loadContacts(Contact contacts[], int *count) {
    FILE *file = fopen("contacts.txt", "r");
    if (file == NULL) {
        printf("No previously saved contacts found.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%14[^\n]\n", contacts[*count].name, contacts[*count].phone) == 2) {
        (*count)++;
        if (*count >= MAX_CONTACTS) break;  // Prevent overflow
    }
    fclose(file);
    printf("Contacts loaded successfully!\n");
}

int main() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    int choice;
    
    loadContacts(contacts, &count);

    do {
        printf("\nPhone Book Menu\n");
        printf("1. Add Contact\n");
        printf("2. List Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save Contacts\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact(contacts, &count);
                break;
            case 2:
                listContacts(contacts, count);
                break;
            case 3:
                searchContact(contacts, count);
                break;
            case 4:
                deleteContact(contacts, &count);
                break;
            case 5:
                saveContacts(contacts, count);
                break;
            case 6:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}