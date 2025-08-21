//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_LEN 50
#define PHONE_LEN 15

typedef struct {
    char name[NAME_LEN];
    char phone[PHONE_LEN];
} Contact;

Contact phonebook[MAX_CONTACTS];
int contact_count = 0;

void add_contact() {
    if (contact_count >= MAX_CONTACTS) {
        printf("Phonebook is full!\n");
        return;
    }
    Contact new_contact;
    printf("Enter name: ");
    fgets(new_contact.name, NAME_LEN, stdin);
    new_contact.name[strcspn(new_contact.name, "\n")] = 0; // Remove newline
    printf("Enter phone: ");
    fgets(new_contact.phone, PHONE_LEN, stdin);
    new_contact.phone[strcspn(new_contact.phone, "\n")] = 0; // Remove newline
    phonebook[contact_count++] = new_contact;
    printf("Contact added!\n");
}

void search_contact() {
    char name[NAME_LEN];
    printf("Enter name to search: ");
    fgets(name, NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline
    for (int i = 0; i < contact_count; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            printf("Found: %s - %s\n", phonebook[i].name, phonebook[i].phone);
            return;
        }
    }
    printf("Contact not found!\n");
}

void delete_contact() {
    char name[NAME_LEN];
    printf("Enter name to delete: ");
    fgets(name, NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline
    for (int i = 0; i < contact_count; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            for (int j = i; j < contact_count - 1; j++) {
                phonebook[j] = phonebook[j + 1];
            }
            contact_count--;
            printf("Contact deleted!\n");
            return;
        }
    }
    printf("Contact not found!\n");
}

void display_contacts() {
    if (contact_count == 0) {
        printf("No contacts in the phonebook.\n");
        return;
    }
    printf("Contacts:\n");
    for (int i = 0; i < contact_count; i++) {
        printf("%s - %s\n", phonebook[i].name, phonebook[i].phone);
    }
}

int main() {
    char choice;
    while (1) {
        printf("\nPhone Book Menu:\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Delete Contact\n");
        printf("4. Display All Contacts\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        choice = getchar();
        getchar(); // To consume newline character

        switch (choice) {
            case '1':
                add_contact();
                break;
            case '2':
                search_contact();
                break;
            case '3':
                delete_contact();
                break;
            case '4':
                display_contacts();
                break;
            case '5':
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    return 0;
}