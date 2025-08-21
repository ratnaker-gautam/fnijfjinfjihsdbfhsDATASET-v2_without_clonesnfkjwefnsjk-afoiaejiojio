//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_CONTACT_LENGTH 15
#define ARRAY_SIZE 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char contact[MAX_CONTACT_LENGTH];
} Contact;

Contact *contacts = NULL;
int contact_count = 0;

// Function declarations
void addContact();
void viewContacts();
void saveContacts();
void loadContacts();
void freeContacts();
int validateContact(const char *contact);

int main() {
    int choice;

    contacts = (Contact *)malloc(ARRAY_SIZE * sizeof(Contact));
    if (contacts == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    loadContacts();

    while (1) {
        printf("\nContact Management System\n");
        printf("1. Add Contact\n");
        printf("2. View Contacts\n");
        printf("3. Save Contacts\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Invalid input. Please enter a number.\n");
            while(getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                addContact();
                break;
            case 2:
                viewContacts();
                break;
            case 3:
                saveContacts();
                break;
            case 4:
                freeContacts();
                return EXIT_SUCCESS;
            default:
                fprintf(stderr, "Invalid choice. Please try again.\n");
                break;
        }
    }

    freeContacts();
    return EXIT_SUCCESS;
}

void addContact() {
    if (contact_count >= ARRAY_SIZE) {
        fprintf(stderr, "Contact list is full, cannot add more contacts.\n");
        return;
    }

    printf("Enter name: ");
    if (scanf("%s", contacts[contact_count].name) != 1) {
        fprintf(stderr, "Invalid input for name.\n");
        return;
    }

    printf("Enter contact (10 digits): ");
    char temp_contact[MAX_CONTACT_LENGTH];
    if (scanf("%s", temp_contact) != 1 || !validateContact(temp_contact)) {
        fprintf(stderr, "Invalid contact number. It must be 10 digits.\n");
        return;
    }
    
    strcpy(contacts[contact_count].contact, temp_contact);
    contact_count++;
    printf("Contact added successfully!\n");
}

void viewContacts() {
    if (contact_count == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("\nContact List:\n");
    for (int i = 0; i < contact_count; i++) {
        printf("%d. %s - %s\n", i + 1, contacts[i].name, contacts[i].contact);
    }
}

void saveContacts() {
    FILE *file = fopen("contacts.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Failed to open file for writing.\n");
        return;
    }

    for (int i = 0; i < contact_count; i++) {
        fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].contact);
    }

    fclose(file);
    printf("Contacts saved successfully!\n");
}

void loadContacts() {
    FILE *file = fopen("contacts.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "No existing contacts to load.\n");
        return;
    }

    while (fscanf(file, "%49[^,],%14[^\n]\n", contacts[contact_count].name, contacts[contact_count].contact) == 2) {
        contact_count++;
        if (contact_count >= ARRAY_SIZE) {
            fprintf(stderr, "Contact list exceeded maximum size, stopping load process.\n");
            break;
        }
    }

    fclose(file);
    printf("%d contacts loaded successfully!\n", contact_count);
}

void freeContacts() {
    free(contacts);
    printf("Resources released successfully.\n");
}

int validateContact(const char *contact) {
    if (strlen(contact) != 10) {
        return 0;
    }
    
    for (int i = 0; i < 10; i++) {
        if (contact[i] < '0' || contact[i] > '9') {
            return 0;
        }
    }
    
    return 1;
}