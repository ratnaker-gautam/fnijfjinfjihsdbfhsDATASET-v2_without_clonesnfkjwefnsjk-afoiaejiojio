//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int count;
} PhoneBook;

// Function prototypes
void display_menu();
void add_contact(PhoneBook *pb);
void display_contacts(const PhoneBook *pb);
void search_contact(const PhoneBook *pb);
void delete_contact(PhoneBook *pb);
void save_contacts(const PhoneBook *pb, const char *filename);
void load_contacts(PhoneBook *pb, const char *filename);

int main() {
    PhoneBook phoneBook = { .count = 0 };
    char filename[] = "contacts.txt";
    load_contacts(&phoneBook, filename);

    int choice;
    while (1) {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                add_contact(&phoneBook);
                break;
            case 2:
                display_contacts(&phoneBook);
                break;
            case 3:
                search_contact(&phoneBook);
                break;
            case 4:
                delete_contact(&phoneBook);
                break;
            case 5:
                save_contacts(&phoneBook, filename);
                printf("Contacts saved!\n");
                break;
            case 6:
                printf("Exiting the program.\n");
                save_contacts(&phoneBook, filename);
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}

void display_menu() {
    printf("\n=== Phone Book Menu ===\n");
    printf("1. Add Contact\n");
    printf("2. Display Contacts\n");
    printf("3. Search Contact\n");
    printf("4. Delete Contact\n");
    printf("5. Save Contacts\n");
    printf("6. Exit\n");
}

void add_contact(PhoneBook *pb) {
    if (pb->count >= MAX_CONTACTS) {
        printf("Phone book is full!\n");
        return;
    }
    
    printf("Enter name: ");
    fgets(pb->contacts[pb->count].name, MAX_NAME_LENGTH, stdin);
    pb->contacts[pb->count].name[strcspn(pb->contacts[pb->count].name, "\n")] = 0; // Remove newline

    printf("Enter phone: ");
    fgets(pb->contacts[pb->count].phone, MAX_PHONE_LENGTH, stdin);
    pb->contacts[pb->count].phone[strcspn(pb->contacts[pb->count].phone, "\n")] = 0; // Remove newline

    pb->count++;
    printf("Contact added!\n");
}

void display_contacts(const PhoneBook *pb) {
    if (pb->count == 0) {
        printf("No contacts available.\n");
        return;
    }

    printf("\n=== Contacts ===\n");
    for (int i = 0; i < pb->count; i++) {
        printf("%d. %s - %s\n", i + 1, pb->contacts[i].name, pb->contacts[i].phone);
    }
}

void search_contact(const PhoneBook *pb) {
    char search[MAX_NAME_LENGTH];
    printf("Enter name to search: ");
    fgets(search, MAX_NAME_LENGTH, stdin);
    search[strcspn(search, "\n")] = 0; // Remove newline

    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(search, pb->contacts[i].name) == 0) {
            printf("Found: %s - %s\n", pb->contacts[i].name, pb->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found!\n");
}

void delete_contact(PhoneBook *pb) {
    char name[MAX_NAME_LENGTH];
    printf("Enter name to delete: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline

    for (int i = 0; i < pb->count; i++) {
        if (strcasecmp(name, pb->contacts[i].name) == 0) {
            for (int j = i; j < pb->count - 1; j++) {
                pb->contacts[j] = pb->contacts[j + 1];
            }
            pb->count--;
            printf("Contact deleted!\n");
            return;
        }
    }
    printf("Contact not found!\n");
}

void save_contacts(const PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Could not open file for saving!\n");
        return;
    }

    for (int i = 0; i < pb->count; i++) {
        fprintf(file, "%s\n%s\n", pb->contacts[i].name, pb->contacts[i].phone);
    }
    fclose(file);
}

void load_contacts(PhoneBook *pb, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("No previous contacts found, starting fresh.\n");
        return;
    }

    while (fgets(pb->contacts[pb->count].name, MAX_NAME_LENGTH, file)) {
        pb->contacts[pb->count].name[strcspn(pb->contacts[pb->count].name, "\n")] = 0; // Remove newline
        fgets(pb->contacts[pb->count].phone, MAX_PHONE_LENGTH, file);
        pb->contacts[pb->count].phone[strcspn(pb->contacts[pb->count].phone, "\n")] = 0; // Remove newline
        pb->count++;
    }
    fclose(file);
}