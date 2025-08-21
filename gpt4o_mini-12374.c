//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} Contact;

void add_contact(Contact contacts[], int *count) {
    if (*count >= MAX_ENTRIES) {
        printf("Phone book is full, unable to add more contacts.\n");
        return;
    }
    
    printf("Enter name: ");
    fgets(contacts[*count].name, NAME_LENGTH, stdin);
    contacts[*count].name[strcspn(contacts[*count].name, "\n")] = 0; // Remove newline

    printf("Enter phone number: ");
    fgets(contacts[*count].phone, PHONE_LENGTH, stdin);
    contacts[*count].phone[strcspn(contacts[*count].phone, "\n")] = 0; // Remove newline

    (*count)++;
    printf("Contact added successfully.\n");
}

void display_contacts(const Contact contacts[], int count) {
    if (count == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("\nPhone Book Contacts:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

void search_contact(const Contact contacts[], int count) {
    if (count == 0) {
        printf("No contacts available to search.\n");
        return;
    }
    
    char search_name[NAME_LENGTH];
    printf("Enter name to search: ");
    fgets(search_name, NAME_LENGTH, stdin);
    search_name[strcspn(search_name, "\n")] = 0; // Remove newline

    for (int i = 0; i < count; i++) {
        if (strcmp(contacts[i].name, search_name) == 0) {
            printf("Found Contact: Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void delete_contact(Contact contacts[], int *count) {
    if (*count == 0) {
        printf("No contacts available to delete.\n");
        return;
    }
    
    char delete_name[NAME_LENGTH];
    printf("Enter name to delete: ");
    fgets(delete_name, NAME_LENGTH, stdin);
    delete_name[strcspn(delete_name, "\n")] = 0; // Remove newline

    for (int i = 0; i < *count; i++) {
        if (strcmp(contacts[i].name, delete_name) == 0) {
            for (int j = i; j < *count - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            (*count)--;
            printf("Contact deleted successfully.\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

void save_contacts(const Contact contacts[], int count) {
    FILE *file = fopen("phonebook.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].phone);
    }
    
    fclose(file);
    printf("Contacts saved to phonebook.txt.\n");
}

void load_contacts(Contact contacts[], int *count) {
    FILE *file = fopen("phonebook.txt", "r");
    if (file == NULL) {
        printf("No saved contacts found.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%14[^\n]\n", contacts[*count].name, contacts[*count].phone) == 2) {
        (*count)++;
    }
    
    fclose(file);
    printf("Contacts loaded from phonebook.txt.\n");
}

int main() {
    Contact contacts[MAX_ENTRIES];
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
        printf("6. Load Contacts\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character left by scanf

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
                load_contacts(contacts, &count);
                break;
            case 7:
                printf("Exiting phone book. Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 7);

    return 0;
}