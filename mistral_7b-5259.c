//MISTRAL-7B DATASET v1.0 Category: Phone Book ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define structure for phone book entry
typedef struct {
    char name[50];
    char phone[20];
} Contact;

// Function to add contact to phone book
void addContact(Contact contacts[], int *size) {
    if (*size >= 100) {
        printf("Oops! Phone book is full.\n");
        return;
    }

    printf("Enter name: ");
    fgets(contacts[*size].name, sizeof(contacts[*size].name), stdin);
    *strchr(contacts[*size].name, '\n') = '\0'; // Remove newline character

    printf("Enter phone number: ");
    fgets(contacts[*size].phone, sizeof(contacts[*size].phone), stdin);
    *strchr(contacts[*size].phone, '\n') = '\0'; // Remove newline character

    printf("Contact added successfully!\n");
    (*size)++;
}

// Function to search contact by name
int searchContactByName(Contact contacts[], int size, char name[]) {
    for (int i = 0; i < size; i++) {
        if (strstr(contacts[i].name, name) != NULL) {
            return i;
        }
    }

    printf("Contact not found!\n");
    return -1;
}

// Function to print all contacts
void printContacts(Contact contacts[], int size) {
    printf("\nPhone Book:\n");

    for (int i = 0; i < size; i++) {
        printf("%d. %s - %s\n", i+1, contacts[i].name, contacts[i].phone);
    }
}

int main() {
    int size = 0;
    Contact contacts[100];

    while (1) {
        printf("\n--- WELCOME TO C-PHONE-BOOK v1.0 ---");
        printf("\n1. Add Contact");
        printf("\n2. Search Contact");
        printf("\n3. Print All Contacts");
        printf("\n4. Quit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact(contacts, &size);
                break;
            case 2: {
                char name[50];
                printf("Enter name to search: ");
                fgets(name, sizeof(name), stdin);
                *strchr(name, '\n') = '\0'; // Remove newline character
                int index = searchContactByName(contacts, size, name);
                if (index != -1) {
                    printf("Contact found: %s - %s\n", contacts[index].name, contacts[index].phone);
                }
                break;
            }
            case 3:
                printContacts(contacts, size);
                break;
            case 4:
                printf("Goodbye! Have a nice day!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}