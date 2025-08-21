//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15
#define FILE_NAME "contacts.txt"

typedef struct Contact {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

void add_contact();
void display_contacts();
void search_contact();
void delete_contact();
void load_contacts(Contact contacts[], int *count);
void save_contacts(Contact contacts[], int count);

int main() {
    int choice;

    do {
        printf("\n--- Contact Management System ---\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                add_contact();
                break;
            case 2:
                display_contacts();
                break;
            case 3:
                search_contact();
                break;
            case 4:
                delete_contact();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}

void add_contact() {
    Contact new_contact;

    printf("Enter name: ");
    fgets(new_contact.name, NAME_LENGTH, stdin);
    new_contact.name[strcspn(new_contact.name, "\n")] = '\0'; // Remove newline

    printf("Enter phone number: ");
    fgets(new_contact.phone, PHONE_LENGTH, stdin);
    new_contact.phone[strcspn(new_contact.phone, "\n")] = '\0'; // Remove newline

    FILE *file = fopen(FILE_NAME, "a");
    if (file == NULL) {
        perror("Unable to open file");
        return;
    }

    fprintf(file, "%s,%s\n", new_contact.name, new_contact.phone);
    fclose(file);
    printf("Contact added successfully!\n");
}

void display_contacts() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;

    load_contacts(contacts, &count);

    if (count == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("\n--- Contact List ---\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
    }
}

void load_contacts(Contact contacts[], int *count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        *count = 0;
        return;
    }

    while (fscanf(file, "%49[^,],%14[^\n]\n", contacts[*count].name, contacts[*count].phone) != EOF) {
        (*count)++;
        if (*count >= MAX_CONTACTS) break;
    }

    fclose(file);
}

void search_contact() {
    char name[NAME_LENGTH];
    Contact contacts[MAX_CONTACTS];
    int count = 0;

    load_contacts(contacts, &count);

    printf("Enter name to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, name) == 0) {
            printf("Found: Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Contact not found.\n");
    }
}

void delete_contact() {
    char name[NAME_LENGTH];
    Contact contacts[MAX_CONTACTS];
    int count = 0;

    load_contacts(contacts, &count);

    printf("Enter name to delete: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';

    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        perror("Unable to open file");
        return;
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, name) != 0) {
            fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].phone);
        } else {
            found = 1;
        }
    }

    fclose(file);

    if (found) {
        printf("Contact deleted successfully!\n");
    } else {
        printf("Contact not found.\n");
    }
}