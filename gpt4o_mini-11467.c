//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_SIZE 50
#define PHONE_SIZE 15
#define FILENAME "contacts.txt"

typedef struct {
    char name[NAME_SIZE];
    char phone[PHONE_SIZE];
} Contact;

void addContact(Contact contacts[], int *count) {
    if (*count >= MAX_CONTACTS) {
        printf("Contact list is full! Cannot add more contacts.\n");
        return;
    }
    
    printf("Enter name: ");
    scanf("%s", contacts[*count].name);
    printf("Enter phone number: ");
    scanf("%s", contacts[*count].phone);
    
    (*count)++;
    printf("Contact added successfully!\n");
}

void viewContacts(Contact contacts[], int count) {
    if (count == 0) {
        printf("No contacts to display!\n");
        return;
    }
    
    printf("Your Contacts:\n");
    for (int i = 0; i < count; i++) {
        printf("Contact %d: %s - %s\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}

void deleteContact(Contact contacts[], int *count) {
    if (*count == 0) {
        printf("No contacts to delete!\n");
        return;
    }

    char name[NAME_SIZE];
    printf("Enter the name of the contact to delete: ");
    scanf("%s", name);

    int found = 0;
    for (int i = 0; i < *count; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            for (int j = i; j < *count - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            (*count)--;
            found = 1;
            printf("Contact %s deleted successfully!\n", name);
            break;
        }
    }

    if (!found) {
        printf("Contact not found!\n");
    }
}

void saveContactsToFile(Contact contacts[], int count) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Could not open file for writing!\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].phone);
    }

    fclose(file);
    printf("Contacts saved to %s successfully!\n", FILENAME);
}

void loadContactsFromFile(Contact contacts[], int *count) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("No existing contacts found! Starting fresh.\n");
        return;
    }
    
    while (fscanf(file, "%49[^,],%14[^\n]\n", contacts[*count].name, contacts[*count].phone) == 2) {
        (*count)++;
        if (*count >= MAX_CONTACTS) break;
    }

    fclose(file);
    printf("Contacts loaded successfully! (%d contacts)\n", *count);
}

int main() {
    Contact contacts[MAX_CONTACTS];
    int count = 0;
    
    loadContactsFromFile(contacts, &count);

    while (1) {
        printf("\nContact Book Menu:\n");
        printf("1. Add Contact\n");
        printf("2. View Contacts\n");
        printf("3. Delete Contact\n");
        printf("4. Save Contacts\n");
        printf("5. Exit\n");
        printf("Choose an option (1-5): ");
        
        int option;
        scanf("%d", &option);
        
        switch (option) {
            case 1:
                addContact(contacts, &count);
                break;
            case 2:
                viewContacts(contacts, count);
                break;
            case 3:
                deleteContact(contacts, &count);
                break;
            case 4:
                saveContactsToFile(contacts, count);
                break;
            case 5:
                printf("Goodbye! Have a great day!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}