//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: ultraprecise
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

void add_contact(Contact contacts[], int *count);
void display_contacts(const Contact contacts[], int count);
void search_contact(const Contact contacts[], int count);
void delete_contact(Contact contacts[], int *count);
void save_contacts(const Contact contacts[], int count);
void load_contacts(Contact contacts[], int *count);
void clear_buffer();

int main() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    int choice;

    load_contacts(contacts, &count);

    while (1) {
        printf("\n*** Phone Book Menu ***\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save and Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clear_buffer();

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
                printf("Exiting... Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

void add_contact(Contact contacts[], int *count) {
    if (*count >= MAX_CONTACTS) {
        printf("Phone book is full! Cannot add more contacts.\n");
        return;
    }
    
    printf("Enter name: ");
    fgets(contacts[*count].name, NAME_LENGTH, stdin);
    contacts[*count].name[strcspn(contacts[*count].name, "\n")] = '\0'; // Remove newline

    printf("Enter phone number: ");
    fgets(contacts[*count].phone, PHONE_LENGTH, stdin);
    contacts[*count].phone[strcspn(contacts[*count].phone, "\n")] = '\0'; // Remove newline

    (*count)++;
    printf("Contact added successfully.\n");
}

void display_contacts(const Contact contacts[], int count) {
    if (count == 0) {
        printf("No contacts to display.\n");
        return;
    }
    
    printf("\nContact List:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

void search_contact(const Contact contacts[], int count) {
    char name[NAME_LENGTH];
    printf("Enter name to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove newline

    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, name) == 0) {
            printf("Found: Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void delete_contact(Contact contacts[], int *count) {
    int index;
    printf("Enter the index of the contact to delete: ");
    scanf("%d", &index);
    clear_buffer();

    if (index < 1 || index > *count) {
        printf("Invalid index! Contact not found.\n");
        return;
    }

    for (int i = index - 1; i < *count - 1; i++) {
        contacts[i] = contacts[i + 1];
    }
    (*count)--;
    printf("Contact deleted successfully.\n");
}

void save_contacts(const Contact contacts[], int count) {
    FILE *file = fopen("phonebook.txt", "w");
    if (!file) {
        perror("Error opening file");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved successfully.\n");
}

void load_contacts(Contact contacts[], int *count) {
    FILE *file = fopen("phonebook.txt", "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    while (fscanf(file, "%49[^,],%14[^\n]\n", contacts[*count].name, contacts[*count].phone) == 2) {
        (*count)++;
    }
    fclose(file);
    printf("Contacts loaded successfully.\n");
}

void clear_buffer() {
    while (getchar() != '\n');
}