//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15
#define EMAIL_LENGTH 50
#define FILE_NAME "addressbook.txt"

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
    char email[EMAIL_LENGTH];
} Contact;

void add_contact();
void display_contacts();
void search_contact();
void delete_contact();
void save_contacts(Contact *contacts, int count);
int load_contacts(Contact *contacts);

void display_menu() {
    printf("\n---- Address Book ----\n");
    printf("1. Add Contact\n");
    printf("2. Display Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Exit\n");
    printf("----------------------\n");
    printf("Choose an option: ");
}

int main() {
    int choice;

    while (1) {
        display_menu();
        scanf("%d", &choice);
        getchar(); // Clear newline from input buffer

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
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void add_contact() {
    Contact contact;
    FILE *file;

    printf("Enter name: ");
    fgets(contact.name, NAME_LENGTH, stdin);
    contact.name[strcspn(contact.name, "\n")] = 0; // Remove newline

    printf("Enter phone: ");
    fgets(contact.phone, PHONE_LENGTH, stdin);
    contact.phone[strcspn(contact.phone, "\n")] = 0; // Remove newline

    printf("Enter email: ");
    fgets(contact.email, EMAIL_LENGTH, stdin);
    contact.email[strcspn(contact.email, "\n")] = 0; // Remove newline

    file = fopen(FILE_NAME, "a");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    fprintf(file, "%s;%s;%s\n", contact.name, contact.phone, contact.email);
    fclose(file);
    printf("Contact added successfully!\n");
}

void display_contacts() {
    Contact contacts[MAX_CONTACTS];
    int count = load_contacts(contacts);

    if (count == 0) {
        printf("No contacts found!\n");
        return;
    }

    printf("\n--- Contacts ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Name: %s, Phone: %s, Email: %s\n", i + 1, contacts[i].name, contacts[i].phone, contacts[i].email);
    }
    printf("----------------\n");
}

void search_contact() {
    char name[NAME_LENGTH];
    Contact contacts[MAX_CONTACTS];
    int count = load_contacts(contacts);

    printf("Enter name to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    int found = 0;
    printf("\n--- Search Results ---\n");
    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, name) == 0) {
            printf("Found: Name: %s, Phone: %s, Email: %s\n", contacts[i].name, contacts[i].phone, contacts[i].email);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Contact not found!\n");
    }
    printf("----------------------\n");
}

void delete_contact() {
    char name[NAME_LENGTH];
    Contact contacts[MAX_CONTACTS];
    int count = load_contacts(contacts);

    printf("Enter name to delete: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, name) == 0) {
            found = 1;
            printf("Deleted: %s\n", contacts[i].name);
        } else {
            fprintf(file, "%s;%s;%s\n", contacts[i].name, contacts[i].phone, contacts[i].email);
        }
    }
    fclose(file);

    if (!found) {
        printf("Contact not found to delete!\n");
    }
}

void save_contacts(Contact *contacts, int count) {
    FILE *file = fopen(FILE_NAME, "w");
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s;%s;%s\n", contacts[i].name, contacts[i].phone, contacts[i].email);
    }
    fclose(file);
}

int load_contacts(Contact *contacts) {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        return 0; // File doesn't exist or can't be opened
    }

    int count = 0;
    while (fscanf(file, "%49[^;];%14[^;];%49[^\n]\n", contacts[count].name, contacts[count].phone, contacts[count].email) == 3) {
        count++;
    }
    fclose(file);
    return count;
}