//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15
#define MAX_CONTACTS 100
#define FILENAME "phonebook.dat"

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Contact;

void add_contact(FILE *file);
void display_contacts();
void search_contact();
void delete_contact();
void save_contacts(Contact contacts[], int count);
int load_contacts(Contact contacts[]);

int main() {
    int choice;
    
    while (1) {
        printf("\n--- Phone Book Menu ---\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                {
                    FILE *file = fopen(FILENAME, "a");
                    if (file == NULL) {
                        perror("Unable to open file");
                        exit(1);
                    }
                    add_contact(file);
                    fclose(file);
                }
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
                printf("Exiting the phone book...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}

void add_contact(FILE *file) {
    Contact new_contact;
    
    printf("Enter name: ");
    fgets(new_contact.name, MAX_NAME_LENGTH, stdin);
    new_contact.name[strcspn(new_contact.name, "\n")] = 0; // remove newline

    printf("Enter phone: ");
    fgets(new_contact.phone, MAX_PHONE_LENGTH, stdin);
    new_contact.phone[strcspn(new_contact.phone, "\n")] = 0; // remove newline

    fprintf(file, "%s;%s\n", new_contact.name, new_contact.phone);
    printf("Contact added successfully!\n");
}

void display_contacts() {
    Contact contacts[MAX_CONTACTS];
    int count = load_contacts(contacts);
    
    if (count == 0) {
        printf("No contacts found!\n");
        return;
    }

    printf("\n--- Contact List ---\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
    }
}

void search_contact() {
    Contact contacts[MAX_CONTACTS];
    int count = load_contacts(contacts);
    char search_name[MAX_NAME_LENGTH];
    int found = 0;

    if (count == 0) {
        printf("No contacts found!\n");
        return;
    }

    printf("Enter the name to search: ");
    fgets(search_name, MAX_NAME_LENGTH, stdin);
    search_name[strcspn(search_name, "\n")] = 0; // remove newline

    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, search_name) == 0) {
            printf("Contact found: Name: %s, Phone: %s\n", contacts[i].name, contacts[i].phone);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Contact not found!\n");
    }
}

void delete_contact() {
    Contact contacts[MAX_CONTACTS];
    int count = load_contacts(contacts);
    char delete_name[MAX_NAME_LENGTH];
    int found = 0;

    if (count == 0) {
        printf("No contacts found!\n");
        return;
    }

    printf("Enter the name to delete: ");
    fgets(delete_name, MAX_NAME_LENGTH, stdin);
    delete_name[strcspn(delete_name, "\n")] = 0; // remove newline


    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        perror("Unable to open file");
        exit(1);
    }

    for (int i = 0; i < count; i++) {
        if (strcasecmp(contacts[i].name, delete_name) != 0) {
            fprintf(file, "%s;%s\n", contacts[i].name, contacts[i].phone);
        } else {
            found = 1;
        }
    }

    fclose(file);

    if (found) {
        printf("Contact deleted successfully!\n");
    } else {
        printf("Contact not found!\n");
    }
}

void save_contacts(Contact contacts[], int count) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        perror("Unable to open file");
        exit(1);
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s;%s\n", contacts[i].name, contacts[i].phone);
    }

    fclose(file);
}

int load_contacts(Contact contacts[]) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        return 0; // No contacts present
    }

    int count = 0;
    while (fscanf(file, "%49[^;];%14[^\n]\n", contacts[count].name, contacts[count].phone) == 2) {
        count++;
        if (count >= MAX_CONTACTS) {
            break; // prevent overflow
        }
    }

    fclose(file);
    return count;
}