//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTACTS 100
#define NAME_SIZE 50
#define PHONE_SIZE 15
#define FILENAME "address_book.txt"

struct Contact {
    char name[NAME_SIZE];
    char phone[PHONE_SIZE];
};

struct AddressBook {
    struct Contact contacts[MAX_CONTACTS];
    int count;
};

void add_contact(struct AddressBook *book) {
    if (book->count >= MAX_CONTACTS) {
        printf("Address book is full!\n");
        return;
    }
    printf("Enter contact name: ");
    fgets(book->contacts[book->count].name, NAME_SIZE, stdin);
    book->contacts[book->count].name[strcspn(book->contacts[book->count].name, "\n")] = 0; // Remove newline
    printf("Enter contact phone: ");
    fgets(book->contacts[book->count].phone, PHONE_SIZE, stdin);
    book->contacts[book->count].phone[strcspn(book->contacts[book->count].phone, "\n")] = 0; // Remove newline
    book->count++;
    printf("Contact added successfully.\n");
}

void display_contacts(const struct AddressBook *book) {
    if (book->count == 0) {
        printf("No contacts available.\n");
        return;
    }
    printf("\n--- Address Book ---\n");
    for (int i = 0; i < book->count; i++) {
        printf("Contact %d: %s - %s\n", i + 1, book->contacts[i].name, book->contacts[i].phone);
    }
}

void search_contact(const struct AddressBook *book, const char *name) {
    for (int i = 0; i < book->count; i++) {
        if (strcasecmp(book->contacts[i].name, name) == 0) {
            printf("Found contact: %s - %s\n", book->contacts[i].name, book->contacts[i].phone);
            return;
        }
    }
    printf("Contact not found.\n");
}

void save_contacts(const struct AddressBook *book) {
    FILE *file = fopen(FILENAME, "w");
    if (!file) {
        perror("Could not open file for writing");
        return;
    }
    for (int i = 0; i < book->count; i++) {
        fprintf(file, "%s,%s\n", book->contacts[i].name, book->contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved to %s\n", FILENAME);
}

void load_contacts(struct AddressBook *book) {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        printf("No saved contacts found. Starting fresh.\n");
        return;
    }
    while (fscanf(file, " %[^\n],%[^\n]\n", book->contacts[book->count].name, book->contacts[book->count].phone) == 2) {
        book->count++;
        if (book->count >= MAX_CONTACTS) break;
    }
    fclose(file);
    printf("Contacts loaded. Total contacts: %d\n", book->count);
}

int main() {
    struct AddressBook myBook = { .count = 0 };
    load_contacts(&myBook);

    int choice;
    char searchName[NAME_SIZE];

    do {
        printf("\n1. Add Contact\n2. Display Contacts\n3. Search Contact\n4. Save Contacts\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline left by scanf

        switch (choice) {
            case 1:
                add_contact(&myBook);
                break;
            case 2:
                display_contacts(&myBook);
                break;
            case 3:
                printf("Enter name to search: ");
                fgets(searchName, NAME_SIZE, stdin);
                searchName[strcspn(searchName, "\n")] = 0;
                search_contact(&myBook, searchName);
                break;
            case 4:
                save_contacts(&myBook);
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}