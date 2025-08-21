//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15
#define FILE_NAME "contacts.txt"

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

void add_contact();
void view_contacts();
void delete_contact();
void load_contacts(Contact contacts[], int *count);
void save_contacts(Contact contacts[], int count);
int find_contact_index(Contact contacts[], int count, const char *name);

int main() {
    int choice;

    while (1) {
        printf("\nContact Management System\n");
        printf("1. Add Contact\n");
        printf("2. View Contacts\n");
        printf("3. Delete Contact\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume newline after integer input

        switch (choice) {
            case 1:
                add_contact();
                break;
            case 2:
                view_contacts();
                break;
            case 3:
                delete_contact();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    }

    return 0;
}

void add_contact() {
    Contact new_contact;
    FILE *file = fopen(FILE_NAME, "a");
    if (!file) {
        perror("Unable to open file");
        return;
    }
    printf("Enter name: ");
    fgets(new_contact.name, NAME_LENGTH, stdin);
    new_contact.name[strcspn(new_contact.name, "\n")] = '\0'; // Remove newline
    printf("Enter phone number: ");
    fgets(new_contact.phone, PHONE_LENGTH, stdin);
    new_contact.phone[strcspn(new_contact.phone, "\n")] = '\0'; // Remove newline

    fprintf(file, "%s,%s\n", new_contact.name, new_contact.phone);
    fclose(file);
    printf("Contact added successfully!\n");
}

void view_contacts() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;

    load_contacts(contacts, &count);

    printf("\nContacts List:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
    }
}

void delete_contact() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;

    load_contacts(contacts, &count);
    char name[NAME_LENGTH];

    printf("Enter name of contact to delete: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove newline

    int index = find_contact_index(contacts, count, name);
    if (index == -1) {
        printf("Contact not found!\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        contacts[i] = contacts[i + 1];
    }
    count--;

    save_contacts(contacts, count);
    printf("Contact deleted successfully!\n");
}

void load_contacts(Contact contacts[], int *count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        perror("Unable to open file for reading");
        *count = 0;
        return;
    }
    
    while (fscanf(file, "%49[^,],%14[^\n]\n", contacts[*count].name, contacts[*count].phone) == 2) {
        (*count)++;
    }
    fclose(file);
}

void save_contacts(Contact contacts[], int count) {
    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        perror("Unable to open file for writing");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].phone);
    }

    fclose(file);
}

int find_contact_index(Contact contacts[], int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Not found
}