//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: optimized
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

void add_contact(Contact contacts[], int *count) {
    if (*count >= MAX_CONTACTS) {
        printf("Phone book is full. Cannot add more contacts.\n");
        return;
    }
    printf("Enter name: ");
    scanf(" %[^\n]", contacts[*count].name);
    printf("Enter phone number: ");
    scanf(" %[^\n]", contacts[*count].phone);
    (*count)++;
    printf("Contact added successfully.\n");
}

void display_contacts(Contact contacts[], int count) {
    if (count == 0) {
        printf("No contacts to display.\n");
        return;
    }
    printf("\nPhone Book Contacts:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

void search_contact(Contact contacts[], int count) {
    char query[NAME_LENGTH];
    printf("Enter the name to search: ");
    scanf(" %[^\n]", query);
    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strstr(contacts[i].name, query) != NULL) {
            printf("Found: Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
            found = 1;
        }
    }
    if (!found) {
        printf("No contact found with the name '%s'.\n", query);
    }
}

void delete_contact(Contact contacts[], int *count) {
    char query[NAME_LENGTH];
    printf("Enter the name of the contact to delete: ");
    scanf(" %[^\n]", query);
    
    for (int i = 0; i < *count; i++) {
        if (strcmp(contacts[i].name, query) == 0) {
            for (int j = i; j < *count - 1; j++) {
                contacts[j] = contacts[j + 1]; // Shift contacts left
            }
            (*count)--;
            printf("Contact '%s' deleted successfully.\n", query);
            return;
        }
    }
    printf("Contact '%s' not found.\n", query);
}

void save_contacts(Contact contacts[], int count) {
    FILE *file = fopen("contacts.txt", "w");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s;%s\n", contacts[i].name, contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved successfully.\n");
}

void load_contacts(Contact contacts[], int *count) {
    FILE *file = fopen("contacts.txt", "r");
    if (file == NULL) {
        printf("No saved contacts found.\n");
        return;
    }
    while (*count < MAX_CONTACTS && fscanf(file, " %49[^;];%14[^\n]\n", contacts[*count].name, contacts[*count].phone) == 2) {
        (*count)++;
    }
    fclose(file);
    printf("Contacts loaded successfully. Total contacts: %d\n", *count);
}

int main() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    int choice;

    load_contacts(contacts, &count);

    do {
        printf("\nPhone Book Menu:\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save Contacts\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_contact(contacts, &count);
                break;
            case 2:
                display_contacts(contacts, count);
                break;
            case 3:
                search_contact(contacts, count);
                break;
            case 4:
                delete_contact(contacts, &count);
                break;
            case 5:
                save_contacts(contacts, count);
                break;
            case 6:
                printf("Exiting the program. Bye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}