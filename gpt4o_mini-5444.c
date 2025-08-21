//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: minimalist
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

typedef struct {
    Contact contacts[MAX_ENTRIES];
    int size;
} PhoneBook;

void initializePhoneBook(PhoneBook* book) {
    book->size = 0;
}

void addContact(PhoneBook* book) {
    if (book->size < MAX_ENTRIES) {
        printf("Enter Name: ");
        fgets(book->contacts[book->size].name, NAME_LENGTH, stdin);
        strtok(book->contacts[book->size].name, "\n"); // Remove newline

        printf("Enter Phone: ");
        fgets(book->contacts[book->size].phone, PHONE_LENGTH, stdin);
        strtok(book->contacts[book->size].phone, "\n"); // Remove newline

        book->size++;
        printf("Contact added successfully!\n");
    } else {
        printf("Phone book is full!\n");
    }
}

void displayContacts(const PhoneBook* book) {
    if (book->size == 0) {
        printf("Phone book is empty!\n");
        return;
    }
    printf("\n--- Phone Book ---\n");
    for (int i = 0; i < book->size; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1,
               book->contacts[i].name, book->contacts[i].phone);
    }
    printf("------------------\n");
}

void searchContact(const PhoneBook* book) {
    char searchName[NAME_LENGTH];
    printf("Enter the name to search: ");
    fgets(searchName, NAME_LENGTH, stdin);
    strtok(searchName, "\n"); // Remove newline

    int found = 0;
    for (int i = 0; i < book->size; i++) {
        if (strcmp(book->contacts[i].name, searchName) == 0) {
            printf("Found: Name: %s, Phone: %s\n",
                   book->contacts[i].name, book->contacts[i].phone);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Contact not found!\n");
    }
}

void deleteContact(PhoneBook* book) {
    char deleteName[NAME_LENGTH];
    printf("Enter the name to delete: ");
    fgets(deleteName, NAME_LENGTH, stdin);
    strtok(deleteName, "\n"); // Remove newline

    int i, found = 0;
    for (i = 0; i < book->size; i++) {
        if (strcmp(book->contacts[i].name, deleteName) == 0) {
            found = 1;
            break;
        }
    }
    if (found) {
        for (int j = i; j < book->size - 1; j++) {
            book->contacts[j] = book->contacts[j + 1];
        }
        book->size--;
        printf("Contact deleted successfully!\n");
    } else {
        printf("Contact not found!\n");
    }
}

void saveToFile(const PhoneBook* book) {
    FILE* file = fopen("phonebook.txt", "w");
    if (file == NULL) {
        printf("Error opening file to save contacts.\n");
        return;
    }
    for (int i = 0; i < book->size; i++) {
        fprintf(file, "%s,%s\n", book->contacts[i].name, book->contacts[i].phone);
    }
    fclose(file);
    printf("Contacts saved successfully!\n");
}

void loadFromFile(PhoneBook* book) {
    FILE* file = fopen("phonebook.txt", "r");
    if (file == NULL) {
        printf("No saved contacts found. Starting a new phone book.\n");
        return;
    }
    while (fscanf(file, "%49[^,],%14[^\n]\n", book->contacts[book->size].name, book->contacts[book->size].phone) == 2) {
        book->size++;
        if (book->size >= MAX_ENTRIES) break;
    }
    fclose(file);
    printf("Contacts loaded successfully!\n");
}

int main() {
    PhoneBook myPhoneBook;
    initializePhoneBook(&myPhoneBook);
    loadFromFile(&myPhoneBook);

    int choice;
    do {
        printf("\nPhone Book Menu:\n");
        printf("1. Add Contact\n");
        printf("2. Display Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Save to File\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from buffer

        switch (choice) {
            case 1:
                addContact(&myPhoneBook);
                break;
            case 2:
                displayContacts(&myPhoneBook);
                break;
            case 3:
                searchContact(&myPhoneBook);
                break;
            case 4:
                deleteContact(&myPhoneBook);
                break;
            case 5:
                saveToFile(&myPhoneBook);
                break;
            case 6:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 6);

    return 0;
}