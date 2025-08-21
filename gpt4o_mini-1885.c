//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15
#define EMAIL_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
    char email[EMAIL_LENGTH];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int count;
} ContactBook;

void initializeContactBook(ContactBook *cb) {
    cb->count = 0;
}

void addContact(ContactBook *cb) {
    if (cb->count < MAX_CONTACTS) {
        printf("Enter Name: ");
        fgets(cb->contacts[cb->count].name, NAME_LENGTH, stdin);
        cb->contacts[cb->count].name[strcspn(cb->contacts[cb->count].name, "\n")] = 0; // Remove newline

        printf("Enter Phone: ");
        fgets(cb->contacts[cb->count].phone, PHONE_LENGTH, stdin);
        cb->contacts[cb->count].phone[strcspn(cb->contacts[cb->count].phone, "\n")] = 0;

        printf("Enter Email: ");
        fgets(cb->contacts[cb->count].email, EMAIL_LENGTH, stdin);
        cb->contacts[cb->count].email[strcspn(cb->contacts[cb->count].email, "\n")] = 0;

        cb->count++;
        printf("Contact added successfully!\n");
    } else {
        printf("Contact book is full!\n");
    }
}

void listContacts(const ContactBook *cb) {
    if (cb->count == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("\nContacts List:\n");
    for (int i = 0; i < cb->count; i++) {
        printf("Contact %d:\n", i + 1);
        printf("Name: %s\n", cb->contacts[i].name);
        printf("Phone: %s\n", cb->contacts[i].phone);
        printf("Email: %s\n\n", cb->contacts[i].email);
    }
}

void deleteContact(ContactBook *cb) {
    if (cb->count == 0) {
        printf("No contacts to delete.\n");
        return;
    }

    int index;
    listContacts(cb);
    printf("Enter the contact number to delete: ");
    scanf("%d", &index);
    getchar(); // Consume newline character

    if (index < 1 || index > cb->count) {
        printf("Invalid contact number.\n");
        return;
    }

    for (int i = index - 1; i < cb->count - 1; i++) {
        cb->contacts[i] = cb->contacts[i + 1];
    }
    cb->count--;
    printf("Contact deleted successfully!\n");
}

void updateContact(ContactBook *cb) {
    if (cb->count == 0) {
        printf("No contacts to update.\n");
        return;
    }

    int index;
    listContacts(cb);
    printf("Enter the contact number to update: ");
    scanf("%d", &index);
    getchar(); // Consume newline character

    if (index < 1 || index > cb->count) {
        printf("Invalid contact number.\n");
        return;
    }

    printf("Update Name: ");
    fgets(cb->contacts[index-1].name, NAME_LENGTH, stdin);
    cb->contacts[index-1].name[strcspn(cb->contacts[index-1].name, "\n")] = 0; 

    printf("Update Phone: ");
    fgets(cb->contacts[index-1].phone, PHONE_LENGTH, stdin);
    cb->contacts[index-1].phone[strcspn(cb->contacts[index-1].phone, "\n")] = 0;

    printf("Update Email: ");
    fgets(cb->contacts[index-1].email, EMAIL_LENGTH, stdin);
    cb->contacts[index-1].email[strcspn(cb->contacts[index-1].email, "\n")] = 0;

    printf("Contact updated successfully!\n");
}

void saveContacts(const ContactBook *cb) {
    FILE *file = fopen("contacts.txt", "w");
    if (file == NULL) {
        perror("Could not open file for writing");
        return;
    }

    for (int i = 0; i < cb->count; i++) {
        fprintf(file, "%s\n%s\n%s\n", cb->contacts[i].name, cb->contacts[i].phone, cb->contacts[i].email);
    }
    fclose(file);
    printf("Contacts saved to contacts.txt\n");
}

void loadContacts(ContactBook *cb) {
    FILE *file = fopen("contacts.txt", "r");
    if (file == NULL) {
        perror("Could not open file for reading");
        return;
    }

    while (fscanf(file, "%49[^\n]\n%14[^\n]\n%49[^\n]\n", cb->contacts[cb->count].name, cb->contacts[cb->count].phone, cb->contacts[cb->count].email) == 3) {
        cb->count++;
    }
    fclose(file);
    printf("Contacts loaded successfully!\n");
}

void displayMenu() {
    printf("\n=== Contact Book ===\n");
    printf("1. Add Contact\n");
    printf("2. List Contacts\n");
    printf("3. Update Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Load Contacts\n");
    printf("7. Exit\n");
    printf("====================\n");
}

int main() {
    ContactBook cb;
    initializeContactBook(&cb);

    int choice;
    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                addContact(&cb);
                break;
            case 2:
                listContacts(&cb);
                break;
            case 3:
                updateContact(&cb);
                break;
            case 4:
                deleteContact(&cb);
                break;
            case 5:
                saveContacts(&cb);
                break;
            case 6:
                loadContacts(&cb);
                break;
            case 7:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}