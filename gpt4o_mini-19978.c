//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: future-proof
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

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int count;
} PhoneBook;

void display_menu();
void add_contact(PhoneBook *phonebook);
void display_contacts(PhoneBook *phonebook);
int find_contact(PhoneBook *phonebook, const char *name);
void delete_contact(PhoneBook *phonebook);
void search_contact(PhoneBook *phonebook);
void save_contacts(PhoneBook *phonebook);
void load_contacts(PhoneBook *phonebook);

int main() {
    PhoneBook phonebook = { .count = 0 };
    int choice;

    load_contacts(&phonebook);

    do {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                add_contact(&phonebook);
                break;
            case 2:
                display_contacts(&phonebook);
                break;
            case 3:
                search_contact(&phonebook);
                break;
            case 4:
                delete_contact(&phonebook);
                break;
            case 5:
                save_contacts(&phonebook);
                printf("Contacts saved successfully!\n");
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void display_menu() {
    printf("\n--- Phone Book Menu ---\n");
    printf("1. Add Contact\n");
    printf("2. Display Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Exit\n");
}

void add_contact(PhoneBook *phonebook) {
    if (phonebook->count >= MAX_CONTACTS) {
        printf("Contact list is full!\n");
        return;
    }
    
    printf("Enter Name: ");
    fgets(phonebook->contacts[phonebook->count].name, NAME_LENGTH, stdin);
    phonebook->contacts[phonebook->count].name[strcspn(phonebook->contacts[phonebook->count].name, "\n")] = 0; // Remove newline

    printf("Enter Phone Number: ");
    fgets(phonebook->contacts[phonebook->count].phone, PHONE_LENGTH, stdin);
    phonebook->contacts[phonebook->count].phone[strcspn(phonebook->contacts[phonebook->count].phone, "\n")] = 0; // Remove newline

    phonebook->count++;
    printf("Contact added successfully!\n");
}

void display_contacts(PhoneBook *phonebook) {
    if (phonebook->count == 0) {
        printf("No contacts to display.\n");
        return;
    }

    printf("\n--- Contact List ---\n");
    for (int i = 0; i < phonebook->count; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, phonebook->contacts[i].name, phonebook->contacts[i].phone);
    }
}

int find_contact(PhoneBook *phonebook, const char *name) {
    for (int i = 0; i < phonebook->count; i++) {
        if (strcasecmp(phonebook->contacts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void delete_contact(PhoneBook *phonebook) {
    char name[NAME_LENGTH];
    printf("Enter the name of the contact to delete: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0;

    int index = find_contact(phonebook, name);
    if (index == -1) {
        printf("Contact not found.\n");
        return;
    }
    
    for (int i = index; i < phonebook->count - 1; i++) {
        phonebook->contacts[i] = phonebook->contacts[i + 1];
    }
    phonebook->count--;
    printf("Contact deleted successfully!\n");
}

void search_contact(PhoneBook *phonebook) {
    char name[NAME_LENGTH];
    printf("Enter the name of the contact to search: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0;

    int index = find_contact(phonebook, name);
    if (index == -1) {
        printf("Contact not found.\n");
        return;
    }

    printf("Contact Found: Name: %s, Phone: %s\n", phonebook->contacts[index].name, phonebook->contacts[index].phone);
}

void save_contacts(PhoneBook *phonebook) {
    FILE *file = fopen("contacts.txt", "w");
    if (file == NULL) {
        printf("Error opening file to save contacts.\n");
        return;
    }

    for (int i = 0; i < phonebook->count; i++) {
        fprintf(file, "%s,%s\n", phonebook->contacts[i].name, phonebook->contacts[i].phone);
    }
    fclose(file);
}

void load_contacts(PhoneBook *phonebook) {
    FILE *file = fopen("contacts.txt", "r");
    if (file == NULL) {
        return; // File may not exist yet
    }

    char line[NAME_LENGTH + PHONE_LENGTH + 2]; // Extra for the comma and newline
    while (fgets(line, sizeof(line), file) && phonebook->count < MAX_CONTACTS) {
        char *comma = strchr(line, ',');

        if (comma) {
            *comma = '\0'; // Split at comma
            strncpy(phonebook->contacts[phonebook->count].name, line, NAME_LENGTH);
            strncpy(phonebook->contacts[phonebook->count].phone, comma + 1, PHONE_LENGTH);
            phonebook->contacts[phonebook->count].phone[strcspn(phonebook->contacts[phonebook->count].phone, "\n")] = 0; // Remove newline
            phonebook->count++;
        }
    }
    fclose(file);
}