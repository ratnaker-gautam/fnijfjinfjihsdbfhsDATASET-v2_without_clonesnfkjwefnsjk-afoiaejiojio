//GPT-4o-mini DATASET v1.0 Category: Phone Book ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
} PhoneEntry;

typedef struct {
    PhoneEntry entries[MAX_ENTRIES];
    int count;
} PhoneBook;

// Function prototypes
void addEntry(PhoneBook *phoneBook);
void displayEntries(const PhoneBook *phoneBook);
void searchEntry(const PhoneBook *phoneBook);
void deleteEntry(PhoneBook *phoneBook);
void savePhoneBook(const PhoneBook *phoneBook);
void loadPhoneBook(PhoneBook *phoneBook);

int main() {
    PhoneBook phoneBook;
    phoneBook.count = 0;

    loadPhoneBook(&phoneBook);

    int choice;
    do {
        printf("\nPhone Book Menu:\n");
        printf("1. Add Entry\n");
        printf("2. Display All Entries\n");
        printf("3. Search Entry\n");
        printf("4. Delete Entry\n");
        printf("5. Save Phone Book\n");
        printf("6. Load Phone Book\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume newline character from the input buffer

        switch(choice) {
            case 1:
                addEntry(&phoneBook);
                break;
            case 2:
                displayEntries(&phoneBook);
                break;
            case 3:
                searchEntry(&phoneBook);
                break;
            case 4:
                deleteEntry(&phoneBook);
                break;
            case 5:
                savePhoneBook(&phoneBook);
                break;
            case 6:
                loadPhoneBook(&phoneBook);
                break;
            case 7:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}

void addEntry(PhoneBook *phoneBook) {
    if (phoneBook->count >= MAX_ENTRIES) {
        printf("Phone Book is full. Cannot add more entries.\n");
        return;
    }
    printf("Enter Name: ");
    fgets(phoneBook->entries[phoneBook->count].name, NAME_LENGTH, stdin);
    phoneBook->entries[phoneBook->count].name[strcspn(phoneBook->entries[phoneBook->count].name, "\n")] = 0; // Remove newline character

    printf("Enter Phone Number: ");
    fgets(phoneBook->entries[phoneBook->count].phone, PHONE_LENGTH, stdin);
    phoneBook->entries[phoneBook->count].phone[strcspn(phoneBook->entries[phoneBook->count].phone, "\n")] = 0; // Remove newline character

    phoneBook->count++;
    printf("Entry added successfully!\n");
}

void displayEntries(const PhoneBook *phoneBook) {
    if (phoneBook->count == 0) {
        printf("Phone Book is empty.\n");
        return;
    }
    printf("\nPhone Book Entries:\n");
    for (int i = 0; i < phoneBook->count; i++) {
        printf("%d. Name: %s, Phone: %s\n", i + 1, phoneBook->entries[i].name, phoneBook->entries[i].phone);
    }
}

void searchEntry(const PhoneBook *phoneBook) {
    char searchName[NAME_LENGTH];
    printf("Enter Name to Search: ");
    fgets(searchName, NAME_LENGTH, stdin);
    searchName[strcspn(searchName, "\n")] = 0; // Remove newline character

    for (int i = 0; i < phoneBook->count; i++) {
        if (strcmp(phoneBook->entries[i].name, searchName) == 0) {
            printf("Found: Name: %s, Phone: %s\n", phoneBook->entries[i].name, phoneBook->entries[i].phone);
            return;
        }
    }
    printf("Entry not found!\n");
}

void deleteEntry(PhoneBook *phoneBook) {
    char deleteName[NAME_LENGTH];
    printf("Enter Name to Delete: ");
    fgets(deleteName, NAME_LENGTH, stdin);
    deleteName[strcspn(deleteName, "\n")] = 0; // Remove newline character

    for (int i = 0; i < phoneBook->count; i++) {
        if (strcmp(phoneBook->entries[i].name, deleteName) == 0) {
            for (int j = i; j < phoneBook->count - 1; j++) {
                phoneBook->entries[j] = phoneBook->entries[j + 1]; // Shift entries left
            }
            phoneBook->count--;
            printf("Entry deleted successfully!\n");
            return;
        }
    }
    printf("Entry not found!\n");
}

void savePhoneBook(const PhoneBook *phoneBook) {
    FILE *file = fopen("phonebook.txt", "w");
    if (file) {
        for (int i = 0; i < phoneBook->count; i++) {
            fprintf(file, "%s,%s\n", phoneBook->entries[i].name, phoneBook->entries[i].phone);
        }
        fclose(file);
        printf("Phone Book saved successfully!\n");
    } else {
        printf("Error saving Phone Book!\n");
    }
}

void loadPhoneBook(PhoneBook *phoneBook) {
    FILE *file = fopen("phonebook.txt", "r");
    if (file) {
        while (fscanf(file, "%49[^,],%14[^\n]\n", phoneBook->entries[phoneBook->count].name, phoneBook->entries[phoneBook->count].phone) == 2) {
            phoneBook->count++;
            if (phoneBook->count >= MAX_ENTRIES) {
                break; // Prevent exceeding max entries
            }
        }
        fclose(file);
        printf("Phone Book loaded successfully! %d entries loaded.\n", phoneBook->count);
    } else {
        printf("No saved Phone Book found. Starting fresh.\n");
    }
}